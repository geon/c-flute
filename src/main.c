#include "constants.h"
#include "flutes/recorder.h"
#include "gimme.h"
#include "note.h"
#include "wav.h"
#include <math.h>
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
	const NoteEvent lastNoteEvent = gimmeNotes[gimmeNoteCount - 1];
	float gimmeDurationSeconds = lastNoteEvent.startSeconds + lastNoteEvent.durationSeconds;

	const size_t sampleRate = sampleRateDefault;
	const size_t numSamples = gimmeDurationSeconds * sampleRate;
	float *samples = malloc(numSamples * sizeof(float));
	if (samples == NULL)
	{
		return 1;
	}

	RecorderFlute flute;
	recorderFluteInit(&flute, sampleRate);

	int noteStartSampleIndex = 0;
	for (size_t index = 0; index < gimmeNoteCount - 1; ++index)
	{
		const NoteEvent currentNoteEvent = gimmeNotes[index];
		const NoteEvent nextNoteEvent = gimmeNotes[index + 1];
		const int noteDurationSamples = floor((nextNoteEvent.startSeconds - currentNoteEvent.startSeconds) * sampleRate);
		renderNote(&flute, noteFromMidi(currentNoteEvent.note + 12), samples + noteStartSampleIndex, noteDurationSamples);
		noteStartSampleIndex += noteDurationSamples;
	}

	writeWav("gimme.wav", samples, numSamples, sampleRate);

	recorderFluteDeinit(&flute);
	free(samples);

	return 0;
}
