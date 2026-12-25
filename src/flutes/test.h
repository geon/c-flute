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

float testFluteStep(
	TestFlute *flute,
	float excitation
);
