#pragma once

#include "../end-hole.h"
#include "../tone-hole.h"
#include "../tube.h"
#include <stddef.h>

typedef struct
{
	Tube upperBore;
	Tube lowerBore;
	EndHole mouth;
	EndHole bell;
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
