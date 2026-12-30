#include "recorder-jet.h"
#include "constants.h"
#include <math.h>
#include <stdlib.h>

// Default tuning constants for the jet-labium model.
static const float boreFlowMemoryFactor = 0.5f;
static const float jetLowPassCutoffHz = 1500.0f; // Real jets cannot wiggle at very high frequencies
static const float minBlowPressure = 0.01f;
static const float maxBlowPressurePa = 300.0f; // Pa at blowPressure = 1.0 (soprano recorder range)
static const float jetConvectionFactor = 0.4f; // Deflection waves travel at ~0.4x jet exit speed
static const float breathNoiseAmount = 0.03f;
static const float labiumGain = 2.5f; // How strongly deflection switches the jet across the edge
static const float jetOutputScale = 0.35f;
static const float dcBlockerPole = 0.995f;
static const uint32_t initialRandomSeed = 22222u;

static float getJetConvectionSpeed(float blowPressure)
{
	float clampedPressure = fmaxf(blowPressure, minBlowPressure);
	float blowPressurePa = clampedPressure * maxBlowPressurePa;

	// Bernoulli's equation gives the air jet exit speed from blowing pressure.
	float jetExitSpeed = sqrtf(2.0f * blowPressurePa / densityOfAir);
	return jetConvectionFactor * jetExitSpeed;
}

void recorderJetInit(
	RecorderJet *jet,
	float windowWidth,
	int sampleRate
)
{
	// Size the delay line for the slowest jet speed so it never overflows.
	float minConvectionSpeed = getJetConvectionSpeed(minBlowPressure);
	float maxTravelTime = windowWidth / minConvectionSpeed;
	size_t delayLength = (size_t)ceilf(maxTravelTime * sampleRate) + 2;
	if (delayLength < 3)
	{
		delayLength = 3;
	}

	jet->delayBuffer = calloc(delayLength, sizeof(float));
	jet->delayLength = delayLength;
	jet->writeIndex = 0;

	jet->prevBorePressure = 0.0f;
	jet->flowFilterAlpha = 1.0f - expf(-2.0f * (float)M_PI * jetLowPassCutoffHz / (float)sampleRate);
	jet->flowFilterState = 0.0f;
	jet->inputDcBlocker = (DcBlocker){0};
	jet->outputDcBlocker = (DcBlocker){0};
	jet->randomState = initialRandomSeed;

	jet->windowWidth = windowWidth;
	jet->sampleRate = (float)sampleRate;
}

void recorderJetDeinit(RecorderJet *jet)
{
	free(jet->delayBuffer);

	jet->delayBuffer = NULL;
	jet->delayLength = 0;
	jet->writeIndex = 0;
}

// Fast white noise in [-1, 1) using the classic 32-bit LCG (Numerical Recipes).
static float nextBreathNoise(RecorderJet *jet)
{
	jet->randomState = jet->randomState * 1664525u + 1013904223u;
	float normalized = (float)(jet->randomState >> 8) / 8388608.0f; // [0, 2)
	return normalized - 1.0f;
}

static float getJetDelaySamples(
	const RecorderJet *jet,
	float blowPressure
)
{
	// Blowing harder speeds up the jet, so it crosses the window in fewer samples.
	float convectionSpeed = getJetConvectionSpeed(blowPressure);
	float travelTime = jet->windowWidth / convectionSpeed;
	return travelTime * jet->sampleRate;
}

// Read a fractional number of samples behind writeIndex using linear interpolation.
static float readJetDelay(
	const RecorderJet *jet,
	float delaySamples
)
{
	float maxDelay = (float)(jet->delayLength - 2);
	if (delaySamples < 1.0f)
	{
		delaySamples = 1.0f;
	}
	if (delaySamples > maxDelay)
	{
		delaySamples = maxDelay;
	}

	float readPos = (float)jet->writeIndex - delaySamples;
	if (readPos < 0.0f)
	{
		readPos += (float)jet->delayLength;
	}

	size_t index0 = (size_t)readPos;
	if (index0 >= jet->delayLength)
	{
		index0 -= jet->delayLength;
	}
	size_t index1 = (index0 + 1) % jet->delayLength;
	float frac = readPos - floorf(readPos);

	return jet->delayBuffer[index0] * (1.0f - frac) + jet->delayBuffer[index1] * frac;
}

static float dcBlockerStep(
	DcBlocker *blocker,
	float input
)
{
	// Remove constant offset using a 1-pole DC blocker:
	// y[n] = x[n] - x[n - 1] + pole * y[n - 1]
	float output = input - blocker->prevInput + dcBlockerPole * blocker->prevOutput;
	blocker->prevInput = input;
	blocker->prevOutput = output;
	return output;
}

// Computes the pressure wave injected into the top of the bore at the labium.
float recorderJetStep(
	RecorderJet *jet,
	float boreIncomingPressure,
	float blowPressure
)
{
	// 1. Acoustic flow at the open mouth deflects the emerging air jet.
	// Remove any trapped DC circulating wave first so the jet cannot latch
	// against the tanh saturation, then apply a gentle low-pass so upper
	// modes do not scream.
	float boreAc = dcBlockerStep(&jet->inputDcBlocker, boreIncomingPressure);
	float rawFlow = boreAc - boreFlowMemoryFactor * jet->prevBorePressure;
	jet->prevBorePressure = boreAc;
	jet->flowFilterState += jet->flowFilterAlpha * (rawFlow - jet->flowFilterState);
	float acousticFlow = jet->flowFilterState;

	// 2. Delay that deflection by the time it takes the jet to reach the labium.
	jet->delayBuffer[jet->writeIndex] = acousticFlow;
	float delaySamples = getJetDelaySamples(jet, blowPressure);
	float deflectedJet = readJetDelay(jet, delaySamples);
	jet->writeIndex = (jet->writeIndex + 1) % jet->delayLength;

	// 3. Add turbulent breath noise scaled by blowing pressure (creates chiff & airiness).
	float breathNoise = nextBreathNoise(jet) * (breathNoiseAmount * blowPressure);

	// 4. Smoothly saturate the jet across the labium edge, then scale by blowing pressure.
	float jetDrive = tanhf(labiumGain * (deflectedJet + breathNoise));
	float rawOutput = jetOutputScale * blowPressure * jetDrive;

	// 5. Remove any DC offset before injecting into the bore.
	return dcBlockerStep(&jet->outputDcBlocker, rawOutput);
}
