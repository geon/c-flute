#include "tone-hole.h"
#include "constants.h"
#include "junction.h"

void toneHoleInit(
	ToneHole *toneHole,
	HalfTube *boreA,
	HalfTube *boreB,
	float boreCrossSectionAreaA,
	float boreCrossSectionAreaB,
	float holeRadius,
	int sampleRate
)
{
	openingInit(&toneHole->opening, holeRadius, sampleRate, endCorrectionFactorFlanged);

	toneHole->bore[0] = boreA;
	toneHole->bore[1] = boreB;

	float areas[3] = {
		boreCrossSectionAreaA,
		boreCrossSectionAreaB,
		getCircleArea(holeRadius)
	};
	getJunctionWeights(3, areas, toneHole->weights);
}

float toneHoleStep(ToneHole *toneHole)
{
	float allIn[3] = {
		halfTubePeek(toneHole->bore[0]),
		halfTubePeek(toneHole->bore[1]),
		toneHole->opening.reflectedPressure
	};
	float allOut[3];

	getJunctionScatter(3, toneHole->weights, allIn, allOut);

	halfTubeWrite(toneHole->bore[0], allOut[0]);
	halfTubeWrite(toneHole->bore[1], allOut[1]);

	OpeningResult result = openingProcess(&toneHole->opening, allOut[2]);
	toneHole->opening = result.opening;

	return result.radiatedPressure;
}
