#include "recorder.h"
#include "../constants.h"
#include "../end-hole.h"
#include "../junction.h"
#include "../note.h"
#include "../recorder-jet.h"
#include "test.h"
#include <assert.h>
#include <math.h>
// #include <stdio.h>

const float holePositions[numBoreSections] = {
	// Distances from the mouth (meters), tuned bottom-up for this cylindrical bore.
	// Thumb hole (D6)
	0.09333f,
	// B5 / C6
	0.10889f,
	// A5 / B5
	0.11667f,
	// G5 / A5
	0.13222f,
	// F5 / G5
	0.15556f,
	// E5 / F5
	0.17889f,
	// D5 / E5
	0.19444f,
	// C#5 / D5
	0.22556f,
	// C5 (open bell end)
	0.28190f,
};

// Individual tone-hole radii (meters), fine-tuned alongside holePositions.
const float holeRadii[numToneHoles] = {
	0.00381f, // Thumb hole
	0.00402f, // Hole 1
	0.00342f, // Hole 2
	0.00288f, // Hole 3
	0.00285f, // Hole 4
	0.00360f, // Hole 5
	0.00308f, // Hole 6
	0.00327f, // Hole 7
};

void recorderFluteInit(RecorderFlute *flute, int sampleRate)
{
	const float boreCrossSectionArea = getCircleArea(0.0075f);
	const float mouthWindowWidth = 0.005f;

	float totalLength = holePositions[numBoreSections - 1];
	float totalRoundTripSamples = 2.0f * sampleRate * (totalLength / speedOfSound);

	size_t sectionSamples[numBoreSections];
	size_t integerOneWaySamples = 0;

	float lastDistance = 0.0f;
	for (size_t index = 0; index < numBoreSections; ++index)
	{
		float currentDistance = holePositions[index];
		float exactSamples = sampleRate * ((currentDistance - lastDistance) / speedOfSound);
		size_t rounded = (size_t)roundf(exactSamples);
		if (rounded < 1)
		{
			rounded = 1;
		}
		sectionSamples[index] = rounded;
		integerOneWaySamples += rounded;
		lastDistance = currentDistance;
	}

	// Put the remaining round-trip fraction in a single FractionalDelay at the mouth.
	// Adjust the last section so the remainder stays in [0.5, 2.5), keeping the
	// all-pass filter well away from 0.0 without shifting the upper tone holes.
	float remainder = totalRoundTripSamples - 2.0f * (float)integerOneWaySamples;
	while (remainder >= 2.5f)
	{
		sectionSamples[numBoreSections - 1] += 1;
		remainder -= 2.0f;
	}
	while (remainder < 0.5f && sectionSamples[numBoreSections - 1] > 1)
	{
		sectionSamples[numBoreSections - 1] -= 1;
		remainder += 2.0f;
	}

	for (size_t index = 0; index < numBoreSections; ++index)
	{
		tubeInitSamples(&flute->boreSections[index], sectionSamples[index]);
	}

	fractionalDelayInit(&flute->fractionalDelay, remainder);

	recorderJetInit(&flute->jet, mouthWindowWidth, sampleRate);
	flute->blowPressure = 0.40f;
	endHoleInit(&flute->mouth, &flute->boreSections[0].a, boreCrossSectionArea, getRectangleArea(mouthWindowWidth, mouthWindowWidth), endCorrectionFactorRectangle, sampleRate);
	endHoleInit(&flute->bell, &flute->boreSections[numBoreSections - 1].b, boreCrossSectionArea, boreCrossSectionArea, endCorrectionFactorUnflanged, sampleRate);

	for (size_t index = 0; index < numToneHoles; ++index)
	{
		toneHoleInit(
			&flute->toneHoles[index],
			&flute->boreSections[index].b,
			&flute->boreSections[index + 1].a,
			boreCrossSectionArea,
			boreCrossSectionArea,
			getCircleArea(holeRadii[index]),
			sampleRate
		);
	}
}

void recorderFluteDeinit(RecorderFlute *flute)
{
	recorderJetDeinit(&flute->jet);
	fractionalDelayDeinit(&flute->fractionalDelay);
	for (size_t index = 0; index < numBoreSections; ++index)
	{
		tubeDeinit(&flute->boreSections[index]);
	}
}

float recorderFluteStep(
	RecorderFlute *flute
)
{
	float excitation = recorderJetStep(&flute->jet, halfTubePeek(flute->mouth.bore), flute->blowPressure);

	float radiated = 0.0f;
	radiated += endHoleStep(&flute->mouth, excitation);
	radiated += endHoleStep(&flute->bell, 0.0f);
	for (size_t index = 0; index < numToneHoles; ++index)
	{
		radiated += toneHoleStep(&flute->toneHoles[index]);
	}

	// Apply the single fractional delay to the wave entering the top of the bore.
	float mouthOut = fractionalDelayStep(&flute->fractionalDelay, flute->mouth.bore->delay.next);
	halfTubeWrite(flute->mouth.bore, mouthOut);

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

	// Like a real recorder, higher notes need slightly firmer blowing pressure
	// to speak cleanly in their intended register without overblowing low notes.
	float blowPressure = 0.34f + 0.025f * (float)fingeringIndex;
	if (blowPressure > 1.0f)
	{
		blowPressure = 1.0f;
	}
	flute->blowPressure = blowPressure;
}
