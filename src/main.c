#include "constants.h"
#include "flutes/recorder.h"
#include "wav.h"
#include <stddef.h>
#include <stdlib.h>

void renderNote(
	RecorderFlute *flute,
	Note note,
	float *output,
	size_t numSamples
)
{
	recorderFluteSetFingers(flute, note);

	for (size_t index = 0; index < numSamples; ++index)
	{
		float excitation = index == 0 ? 1.0f : 0.0f;
		output[index] = recorderFluteStep(flute, excitation);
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

	RecorderFlute flute;
	recorderFluteInit(&flute, sampleRate);

	renderNote(&flute, noteFromMidi(84), samples, sampleRate / 2);
	renderNote(&flute, noteFromMidi(86), samples + sampleRate / 2, sampleRate / 2);

	writeWav("gimme.wav", samples, numSamples, sampleRate);

	recorderFluteDeinit(&flute);
	free(samples);

	return 0;
}
