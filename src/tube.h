#pragma once

#include "delay.h"

typedef enum
{
	TubeEnd_a,
	TubeEnd_b
} TubeEnd;

typedef struct
{
	float radius;
	Delay ab;
	Delay ba;
} Tube;

void tubeInitSamples(
	Tube *tube,
	size_t numSamples
);

void tubeInit(
	Tube *tube,
	int sampleRate,
	float radius,
	float length
);
