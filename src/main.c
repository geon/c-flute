#include "constants.h"
#include "flutes/test.h"
#include "wav.h"
#include <stddef.h>
#include <stdlib.h>

void renderSection(
	TestFlute *flute,
	float holeOpenness,
	float *output,
	size_t numSamples
)
{
	flute->hole.opening.openness = holeOpenness;

	for (size_t index = 0; index < numSamples; ++index)
	{
		float excitation = index == 0 ? 1.0f : 0.0f;
		output[index] = testFluteStep(flute, excitation);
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
