#include "tone-hole.h"
#include "constants.h"
#include "junction.h"
#include <math.h>

static const float fingerTransitionSeconds = 0.005f; // Time to fully open or close a hole

void toneHoleInit(
	ToneHole *toneHole,
	HalfTube *boreA,
	HalfTube *boreB,
	float boreCrossSectionAreaA,
	float boreCrossSectionAreaB,
	float holeArea,
	int sampleRate
)
{
	openingInit(&toneHole->opening, holeArea, sampleRate, endCorrectionFactorFlanged);

	toneHole->bore[0] = boreA;
	toneHole->bore[1] = boreB;

	float areas[3] = {
		boreCrossSectionAreaA,
		boreCrossSectionAreaB,
		holeArea
	};
	getJunctionWeights(3, areas, toneHole->weights);

	toneHole->targetOpenness = toneHole->opening.openness;
	toneHole->opennessStepPerSample = 1.0f / (fingerTransitionSeconds * (float)sampleRate);
}

static void toneHoleUpdateOpenness(ToneHole *toneHole)
{
	float difference = toneHole->targetOpenness - toneHole->opening.openness;
	if (fabsf(difference) <= toneHole->opennessStepPerSample)
	{
		toneHole->opening.openness = toneHole->targetOpenness;
	}
	else if (difference > 0.0f)
	{
		toneHole->opening.openness += toneHole->opennessStepPerSample;
	}
	else
	{
		toneHole->opening.openness -= toneHole->opennessStepPerSample;
	}
}

float toneHoleStep(ToneHole *toneHole)
{
	toneHoleUpdateOpenness(toneHole);

	float allIn[3] = {
		halfTubePeek(toneHole->bore[0]),
		halfTubePeek(toneHole->bore[1]),
		toneHole->opening.reflectedPressure
	};
	float allOut[3];

	getJunctionScatter(3, toneHole->weights, allIn, allOut);

	halfTubeWrite(toneHole->bore[0], allOut[0]);
	halfTubeWrite(toneHole->bore[1], allOut[1]);

	OpeningResult result = openingStep(&toneHole->opening, allOut[2]);
	toneHole->opening = result.opening;

	return result.radiatedPressure;
}
