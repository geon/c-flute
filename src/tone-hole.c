#include "tone-hole.h"
#include "constants.h"
#include "junction.h"

void toneHoleInit(
	ToneHole *toneHole,
	float boreRadiusA,
	float boreRadiusB,
	float holeRadius,
	int sampleRate
)
{
	openingInit(&toneHole->opening, holeRadius, sampleRate, endCorrectionFactorFlanged);

	float radii[3] = {
		boreRadiusA,
		boreRadiusB,
		holeRadius
	};
	getJunctionWeights(3, radii, toneHole->weights);
}

float toneHoleProcess(
	ToneHole *toneHole,
	float const pressuresIn[2],
	float pressuresOut[2]
)
{
	float allIn[3] = {
		pressuresIn[0],
		pressuresIn[1],
		toneHole->opening.reflectedPressure
	};
	float allOut[3];

	getJunctionScatter(3, toneHole->weights, allIn, allOut);

	pressuresOut[0] = allOut[0];
	pressuresOut[1] = allOut[1];

	OpeningResult result = openingProcess(&toneHole->opening, allOut[2]);
	toneHole->opening = result.opening;

	return result.radiatedPressure;
}
