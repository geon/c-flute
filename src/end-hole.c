#include "end-hole.h"
#include "junction.h"

void endHoleInit(
	EndHole *endHole,
	HalfTube *bore,
	float boreRadius,
	float holeRadius,
	float endCorrectionFactor,
	int sampleRate
)
{
	openingInit(&endHole->opening, holeRadius, sampleRate, endCorrectionFactor);
	endHole->bore = bore;

	float areas[2] = {
		getCircleArea(boreRadius),
		getCircleArea(holeRadius)
	};
	getJunctionWeights(2, areas, endHole->weights);
}

float endHoleStep(
	EndHole *endHole,
	float excitation
)
{
	float allIn[2] = {
		halfTubePeek(endHole->bore),
		endHole->opening.reflectedPressure
	};
	float allOut[2];

	getJunctionScatter(2, endHole->weights, allIn, allOut);

	halfTubeWrite(endHole->bore, allOut[0] + excitation);

	OpeningResult result = openingProcess(&endHole->opening, allOut[1]);
	endHole->opening = result.opening;

	return result.radiatedPressure;
}
