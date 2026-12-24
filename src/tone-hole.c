#include "tone-hole.h"
#include "constants.h"

void toneHoleInit(ToneHole *toneHole, float radius, float sampleRate)
{
	openingInit(&toneHole->opening, radius, sampleRate, endCorrectionFactorFlanged);
	// One sample delay is the minimum.
	tubeInitSamples(&toneHole->holeTube, 1);
	junction3WayInit(&toneHole->junction);
}
