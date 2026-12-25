#include "recorder.h"
#include "../constants.h"
#include "../end-hole.h"
#include "../junction.h"
#include "../note.h"
#include "test.h"
#include <assert.h>

void recorderFluteInit(RecorderFlute *flute, int sampleRate)
{
	const float boreCrossSectionArea = getCircleArea(0.0075f);
	const float holeArea = getCircleArea(0.0045f);

	for (size_t index = 0; index < numBoreSections; ++index)
	{
		tubeInit(&flute->boreSections[index], sampleRate, 0.03f);
	}

	endHoleInit(&flute->mouth, &flute->boreSections[0].a, boreCrossSectionArea, getRectangleArea(0.005f, 0.005f), endCorrectionFactorRectangle, sampleRate);
	endHoleInit(&flute->bell, &flute->boreSections[numBoreSections - 1].b, boreCrossSectionArea, boreCrossSectionArea, endCorrectionFactorUnflanged, sampleRate);

	for (size_t index = 0; index < numToneHoles; ++index)
	{
		toneHoleInit(
			&flute->toneHoles[index],
			&flute->boreSections[index].b,
			&flute->boreSections[index + 1].a,
			boreCrossSectionArea,
			boreCrossSectionArea,
			holeArea,
			sampleRate
		);
	}
}

void recorderFluteDeinit(RecorderFlute *flute)
{
	for (size_t index = 0; index < numBoreSections; ++index)
	{
		tubeDeinit(&flute->boreSections[index]);
	}
}

float recorderFluteStep(
	RecorderFlute *flute,
	float excitation
)
{
	float radiated = 0.0f;
	radiated += endHoleStep(&flute->mouth, excitation);
	radiated += endHoleStep(&flute->bell, 0.0f);
	for (size_t index = 0; index < numToneHoles; ++index)
	{
		radiated += toneHoleStep(&flute->toneHoles[index]);
	}

	for (size_t index = 0; index < numBoreSections; ++index)
	{
		tubeAdvance(&flute->boreSections[index]);
	}

	return radiated;
}

typedef char Fingering[numToneHoles];

// o: open
// x: covered
// h: half
const Fingering fingerings[] = {
	// c5
	"xxxxxxxx",
	// d5
	"xxxxxxxo",
	// e5
	"xxxxxxoo",
	// f5
	"xxxxxoox",
	// g5
	"xxxxoooo",
	// a5
	"xxxooooo",
	// b5
	"xxoooooo",
	// c6
	"xoxooooo",
	// d6
	"ooxooooo",
	// e6
	"hxxxxxoo",
	// f6
	"hxxxxoxo"
};

float getOpenness(char fingerState)
{
	switch (fingerState)
	{
		case 'o':
			return 1.0f;

		case 'x':
			return 0.0f;

		case 'h':
			return 0.5f;

		default:
			// Unknown finger state.
			assert(0);
	}
}

void recorderFluteSetFingers(RecorderFlute *flute, Note note)
{
	int fingeringIndex =
		noteToMidi(note) -
		noteToMidi((Note){
			.noteName = NoteName_c,
			.octave = 5
		});

	assert(fingeringIndex >= 0 && fingeringIndex < 11);

	const Fingering *fingering = &fingerings[fingeringIndex];

	for (size_t toneHoleIndex = 0; toneHoleIndex < numToneHoles; ++toneHoleIndex)
	{
		flute->toneHoles[toneHoleIndex].opening.openness =
			getOpenness(*fingering[toneHoleIndex]);
	}
}
