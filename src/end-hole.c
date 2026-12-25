#include "end-hole.h"
#include "constants.h"
#include "junction.h"

void endHoleInit(
	EndHole *endHole,
	HalfTube *bore,
	float holeRadius,
	float endCorrectionFactor,
	int sampleRate
)
{
	openingInit(&endHole->opening, holeRadius, sampleRate, endCorrectionFactor);
	endHole->bore = bore;

	// TODO: Make the weight add up to 1.
	const float equalWeight = 2.0f / 2;
	endHole->weights[0] = equalWeight;
	endHole->weights[1] = equalWeight;
}

float endHoleStep(
	EndHole *endHole,
	float excitation
)
{
	float incident = halfTubePeek(endHole->bore);
	OpeningResult result = openingProcess(&endHole->opening, incident);
	endHole->opening = result.opening;
	halfTubeWrite(endHole->bore, endHole->opening.reflectedPressure + excitation);
	return result.radiatedPressure;
}
