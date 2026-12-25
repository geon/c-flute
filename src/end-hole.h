#pragma once
#include "opening.h"
#include "tube.h"

typedef struct
{
	Opening opening;
	HalfTube *bore;
	float weights[2]; // [0] = bore, [1] = hole
} EndHole;

void endHoleInit(
	EndHole *endHole,
	HalfTube *bore,
	float holeRadius,
	float endCorrectionFactor,
	int sampleRate
);

float endHoleStep(
	EndHole *endHole,
	float excitation
);
