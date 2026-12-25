#include "constants.h"
#include "flutes/test.h"
#include "wav.h"
#include <stddef.h>
#include <stdlib.h>

void testFluteProcess(
	TestFlute *flute,
	const float *excitation,
	float *output,
	size_t numSamples
)
{
	for (size_t i = 0; i < numSamples; ++i)
	{
		output[i] = testFluteStep(flute, excitation[i]);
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

int main()
{
	const size_t sampleRate = sampleRateDefault;
	const size_t numSamples = sampleRate;
	float *samples = malloc(numSamples * sizeof(float));
	if (samples == NULL)
	{
		return 1;
	}

	TestFlute flute;
	testFluteInit(&flute, sampleRate);

	// First second: hole closed. Second second: hole open.
	renderSection(&flute, 0.0f, samples, sampleRate / 2);
	renderSection(&flute, 1.0f, samples + sampleRate / 2, sampleRate / 2);

	writeWav("gimme.wav", samples, numSamples, sampleRate);

	testFluteDeinit(&flute);
	free(samples);

	return 0;
}
