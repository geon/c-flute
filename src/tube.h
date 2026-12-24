#pragma once

#include "delay.h"
#include "opening.h"

typedef struct
{
	float radius;
	Opening *a;
	Opening *b;
	Delay ab;
	Delay ba;
} Tube;

void tubeInit(
	Tube *tube,
	int sampleRate,
	float radius,
	float length,
	Opening *a,
	Opening *b
);
