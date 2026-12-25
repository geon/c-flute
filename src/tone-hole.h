#pragma once
#include "opening.h"
#include "tube.h"

typedef struct
{
	Opening opening;
	HalfTube *bore[2];
	float weights[3]; // [0] = bore A, [1] = bore B, [2] = hole
} ToneHole;

void toneHoleInit(
	ToneHole *toneHole,
	HalfTube *boreA,
	HalfTube *boreB,
	float boreCrossSectionAreaA,
	float boreCrossSectionAreaB,
	float holeRadius,
	int sampleRate
);

float toneHoleStep(ToneHole *toneHole);
