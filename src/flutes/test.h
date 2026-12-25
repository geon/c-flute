#pragma once

#include "../opening.h"
#include "../tone-hole.h"
#include "../tube.h"
#include <stddef.h>

typedef struct
{
	Tube upperBore;
	Tube lowerBore;
	Opening mouth;
	Opening bell;
	ToneHole hole;
} TestFlute;

void testFluteInit(TestFlute *flute, int sampleRate);

void testFluteDeinit(TestFlute *flute);

void testFluteProcess(
	TestFlute *flute,
	const float *excitation,
	float *output,
	size_t numSamples
);

void renderSection(
	TestFlute *flute,
	float holeOpenness,
	float *output,
	size_t numSamples
);
