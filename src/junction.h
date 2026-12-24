#pragma once

#include <stddef.h>

void junctionGetWeights(
	size_t num,
	float const radii[],
	float weights[]
);

void junctionGetScatter(
	size_t num,
	float const weights[],
	float const pressuresIn[],
	float pressuresOut[]
);
