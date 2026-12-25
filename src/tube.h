#pragma once

#include "delay.h"

typedef struct HalfTube HalfTube;

struct HalfTube
{
	Delay delay; // wave leaving the node that holds this HalfTube
	HalfTube *twin; // opposite direction
};

typedef struct
{
	// float radius;
	HalfTube a; // leaves end A -> arrives at end B
	HalfTube b; // leaves end B -> arrives at end A
} Tube;

void tubeInitSamples(
	Tube *tube,
	size_t numSamples
);

void tubeInit(
	Tube *tube,
	int sampleRate,
	// float radius,
	float length
);

void tubeDeinit(Tube *tube);
void tubeAdvance(Tube *tube);

float halfTubePeek(const HalfTube *half);
void halfTubeWrite(HalfTube *half, float sample);
