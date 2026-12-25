#include "delay.h"
#include <stdlib.h>

void delayInit(Delay *delay, size_t length)
{
	delay->capacity = length;
	delay->length = length;
	delay->samples = malloc(length * sizeof(float));
	delay->start = 0;

	for (size_t index = 0; index < length; ++index)
	{
		delay->samples[index] = 0.0f;
	}
}

void delayDeinit(Delay *delay)
{
	free(delay->samples);

	delay->capacity = 0;
	delay->length = 0;
	delay->samples = NULL;
}

float delayPeek(const Delay *delay)
{
	return delay->samples[delay->start];
}

void delayPush(Delay *delay, float sample)
{
	delay->samples[delay->start] = sample;

	delay->start++;
	if (delay->start >= delay->capacity)
	{
		delay->start -= delay->capacity;
	}
}
