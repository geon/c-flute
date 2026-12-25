#include "test.h"
#include "../constants.h"

void testFluteInit(TestFlute *flute, int sampleRate)
{
	const float boreRadius = 0.0075f;
	const float holeRadius = 0.0045f;

	tubeInit(&flute->upperBore, sampleRate, boreRadius, 0.16f);
	tubeInit(&flute->lowerBore, sampleRate, boreRadius, 0.16f);

	openingInit(&flute->mouth, boreRadius, sampleRate, endCorrectionFactorUnflanged);

	openingInit(&flute->bell, boreRadius, sampleRate, endCorrectionFactorUnflanged);

	toneHoleInit(
		&flute->hole,
		&flute->upperBore.b,
		&flute->lowerBore.a,
		boreRadius,
		boreRadius,
		holeRadius,
		sampleRate
	);
}

void testFluteDeinit(TestFlute *flute)
{
	tubeDeinit(&flute->upperBore);
	tubeDeinit(&flute->lowerBore);
}

static float stepTubeOpening(
	Opening *opening,
	HalfTube *tube,
	float excitation
)
{
	float incident = halfTubePeek(tube);
	OpeningResult result = openingProcess(opening, incident);
	*opening = result.opening;
	halfTubeWrite(tube, opening->reflectedPressure + excitation);
	return result.radiatedPressure;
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
		float radiated = 0.0f;
		radiated += stepTubeOpening(&flute->mouth, &flute->upperBore.a, excitation[i]);
		radiated += stepTubeOpening(&flute->bell, &flute->lowerBore.b, 0.0f);
		radiated += toneHoleStep(&flute->hole);
		output[i] = radiated;

		tubeAdvance(&flute->upperBore);
		tubeAdvance(&flute->lowerBore);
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
