#pragma once

#include "tube.h"
#include <stddef.h>

void getJunctionWeights(
	size_t num,
	float const areas[],
	float weights[]
);

void getJunctionScatter(
	size_t num,
	float const weights[],
	float const pressuresIn[],
	float pressuresOut[]
);

float getRectangleArea(float width, float length);

float getCircleArea(float radius);

float getCircleRadius(float area);
