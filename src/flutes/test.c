#include "test.h"
#include "../constants.h"

void testFluteInit(TestFlute *flute, int sampleRate)
{
	const float boreRadius = 0.0075f;
	const float holeRadius = 0.0045f;

	tubeInit(&flute->upperBore, sampleRate, boreRadius, 0.16f);
	tubeInit(&flute->lowerBore, sampleRate, boreRadius, 0.16f);

	openingInit(&flute->mouth, boreRadius, sampleRate, endCorrectionFactorUnflanged);
	flute->mouth.openness = 1.0f;

	openingInit(&flute->bell, boreRadius, sampleRate, endCorrectionFactorUnflanged);
	flute->bell.openness = 1.0f;

	toneHoleInit(&flute->hole, boreRadius, boreRadius, holeRadius, sampleRate);
}

void testFluteDeinit(TestFlute *flute)
{
	delayDeinit(&flute->upperBore.a.delay);
	delayDeinit(&flute->upperBore.b.delay);
	delayDeinit(&flute->lowerBore.a.delay);
	delayDeinit(&flute->lowerBore.b.delay);
}

void testFluteProcess(
	TestFlute *flute,
	const float *excitation,
	float *output,
	size_t numSamples
)
{
	for (size_t i = 0; i < numSamples; ++i)
	{
		// Phase 1: read all arriving waves before pushing any outgoing waves.
		float mouthIn = delayPeek(&flute->upperBore.a.twin->delay);
		float bellIn = delayPeek(&flute->lowerBore.b.twin->delay);
		float holeIn[2] = {
			delayPeek(&flute->upperBore.b.twin->delay),
			delayPeek(&flute->lowerBore.a.twin->delay)
		};

		// Phase 2: process nodes.
		OpeningResult mouthResult = openingProcess(&flute->mouth, mouthIn);
		flute->mouth = mouthResult.opening;

		OpeningResult bellResult = openingProcess(&flute->bell, bellIn);
		flute->bell = bellResult.opening;

		float holeOut[2];
		float holeRadiated = toneHoleProcess(&flute->hole, holeIn, holeOut);

		output[i] = mouthResult.radiatedPressure + holeRadiated + bellResult.radiatedPressure;

		// Phase 3: push all outgoing waves.
		delayPush(&flute->upperBore.a.delay, flute->mouth.reflectedPressure + excitation[i]);
		delayPush(&flute->upperBore.b.delay, holeOut[0]);
		delayPush(&flute->lowerBore.a.delay, holeOut[1]);
		delayPush(&flute->lowerBore.b.delay, flute->bell.reflectedPressure);
	}
}

void renderSection(
	TestFlute *flute,
	float holeOpenness,
	float *output,
	size_t numSamples
)
{
	const size_t blockSize = 64;
	float excitation[blockSize];

	flute->hole.opening.openness = holeOpenness;

	for (size_t offset = 0; offset < numSamples; offset += blockSize)
	{
		size_t count = numSamples - offset;
		if (count > blockSize)
		{
			count = blockSize;
		}

		for (size_t i = 0; i < count; ++i)
		{
			excitation[i] = 0.0f;
		}
		if (offset == 0)
		{
			excitation[0] = 1.0f;
		}

		testFluteProcess(flute, excitation, output + offset, count);
	}
}
