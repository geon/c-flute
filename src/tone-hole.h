#pragma once
#include "opening.h"
#include "tube.h"

typedef struct
{
	Opening opening;
	HalfTube *bore[2];
	float weights[3]; // [0] = bore A, [1] = bore B, [2] = hole

	float targetOpenness; // 0-1, opening.openness ramps smoothly toward this
	float opennessStepPerSample;
} ToneHole;

void toneHoleInit(
	ToneHole *toneHole,
	HalfTube *boreA,
	HalfTube *boreB,
	float boreCrossSectionAreaA,
	float boreCrossSectionAreaB,
	float holeArea,
	int sampleRate
);

float toneHoleStep(ToneHole *toneHole);
