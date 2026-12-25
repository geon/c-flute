#pragma once
#include "opening.h"
#include "tube.h"

// TODO: Might be better joined with ToneHole for a generic Hole.
typedef struct
{
	Opening opening;
	HalfTube *bore;
	float weights[2]; // [0] = bore, [1] = hole
} EndHole;

void endHoleInit(
	EndHole *endHole,
	HalfTube *bore,
	float boreCrossSectionArea,
	float holeArea,
	float endCorrectionFactor,
	int sampleRate
);

float endHoleStep(
	EndHole *endHole,
	float excitation
);
