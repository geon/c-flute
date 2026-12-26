#include "recorder.h"
#include "../constants.h"
#include "../end-hole.h"
#include "../junction.h"
#include "../note.h"
#include "../recorder-jet.h"
#include "test.h"
#include <assert.h>
// #include <stdio.h>

const float holePositions[numBoreSections] = {
	// All distances from the top hole. Baroque standard.
	// Thumb hole
	12.8f / 100,
	// B5
	14.5f / 100,
	// A5
	16.8f / 100,
	// G5
	19.2f / 100,
	// F#5 / F5 (23.0 for German)
	21.5f / 100,
	// E5
	23.2f / 100,
	// D5
	25.0f / 100,
	// C#5
	28.3f / 100,
	// C5 (open end)
	31.5f / 100,
};

void recorderFluteInit(RecorderFlute *flute, int sampleRate)
{
	const float boreCrossSectionArea = getCircleArea(0.0075f);
	const float holeArea = getCircleArea(0.0045f);

	float lastDistance = 0;
	for (size_t index = 0; index < numBoreSections; ++index)
	{
		float currentDistance = holePositions[index];
		tubeInit(&flute->boreSections[index], sampleRate, currentDistance - lastDistance);
		lastDistance = currentDistance;
	}

	init_recorder_jet(&flute->jet, &flute->boreSections[0].a, boreCrossSectionArea, getRectangleArea(0.005f, 0.005f), endCorrectionFactorRectangle, sampleRate);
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
	RecorderFlute *flute
)
{
	float excitation = compute_recorder_jet(&flute->jet, halfTubePeek(flute->mouth.bore), 0.65);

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
	// c#5
	"xxxxxxxh",
	// d5
	"xxxxxxxo",
	// d#5
	"xxxxxxho",
	// e5
	"xxxxxxoo",
	// f5
	"xxxxxoxx",
	// f#5
	"xxxxoxxo",
	// g5
	"xxxxoooo",
	// g#5
	"xxxoxxho",
	// a5
	"xxxooooo",
	// a#5
	"xxoxxooo",
	// b5
	"xxoooooo",
	// c6
	"xoxooooo",
	// c#6
	"oxxooooo",
	// d6
	"ooxooooo",
	// d#6
	"ooxxxxxo",
	// e6
	"hxxxxxoo",
	// f6
	"hxxxxoxo",
	// f#6
	"hxxxoxoo",
	// g6
	"hxxxoooo",
	// g#6
	"hxxoxooo",
	// a6
	"hxxooooo",
	// a#6
	"hxxooxxo",
	// b6
	"hxxoxxoo",
	// c7
	"hxooxxoo",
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

	// if (!(fingeringIndex >= 0 && fingeringIndex < 25))
	// {
	// 	printf("fingeringIndex out of range: %i\n", fingeringIndex);
	// 	fingeringIndex = 0;
	// }
	assert(fingeringIndex >= 0 && fingeringIndex < 25);

	const Fingering *fingering = &fingerings[fingeringIndex];

	for (size_t toneHoleIndex = 0; toneHoleIndex < numToneHoles; ++toneHoleIndex)
	{
		flute->toneHoles[toneHoleIndex].opening.openness =
			getOpenness((*fingering)[toneHoleIndex]);
	}
}
