#pragma once

#include <stddef.h>

typedef struct Delay
{
	float *samples;
	size_t capacity;

	size_t start;
	size_t length;
	float next;

	// Source source;
} Delay;

void delayInit(Delay *delay, size_t length);
void delayDeinit(Delay *delay);
float delayPeek(const Delay *delay);
void delayWrite(Delay *delay, float sample);
void delayAdvance(Delay *delay);
