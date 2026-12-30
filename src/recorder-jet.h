#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct
{
	// Delay line tracking jet deflection as air travels across the mouth window.
	float *delayBuffer;
	size_t delayLength;
	size_t writeIndex;

	// Previous incoming bore pressure and smoothing state for acoustic flow.
	float prevBorePressure;
	float flowFilterAlpha;
	float flowFilterState;

	// DC-blocker filter memory.
	float dcPrevInput;
	float dcPrevOutput;

	// Random state for turbulent breath noise.
	uint32_t randomState;

	// Physical setup.
	float windowWidth; // meters (distance from windway exit to labium)
	float sampleRate;
} RecorderJet;

void recorderJetInit(
	RecorderJet *jet,
	float windowWidth,
	int sampleRate
);

void recorderJetDeinit(RecorderJet *jet);

float recorderJetStep(
	RecorderJet *jet,
	float boreIncomingPressure,
	float blowPressure
);
