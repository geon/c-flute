#pragma once

#include "tube.h"
#include <stddef.h>

void getJunctionWeights(
	size_t num,
	float const radii[],
	float weights[]
);

void getJunctionScatter(
	size_t num,
	float const weights[],
	float const pressuresIn[],
	float pressuresOut[]
);

float getCircleArea(float radius);

float getLabiumHoleEffectiveRadius(float width, float height);
