#pragma once
#include "opening.h"

typedef struct
{
	Opening opening;
	float weights[3]; // [0] = bore A, [1] = bore B, [2] = hole
} ToneHole;

void toneHoleInit(
	ToneHole *toneHole,
	float boreRadiusA,
	float boreRadiusB,
	float holeRadius,
	int sampleRate
);

float toneHoleProcess(
	ToneHole *toneHole,
	float const pressuresIn[2],
	float pressuresOut[2]
);
