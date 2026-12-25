#include "delay.h"
#include <stdlib.h>

void delayInit(Delay *delay, size_t length)
{
	delay->capacity = length;
	delay->length = length;
	delay->samples = malloc(length * sizeof(float));
	delay->start = 0;
	delay->next = 0.0f;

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
	delay->start = 0;
	delay->next = 0.0f;
	delay->samples = NULL;
}

float delayPeek(const Delay *delay)
{
	return delay->samples[delay->start];
}

void delayWrite(Delay *delay, float sample)
{
	delay->next = sample;
}

void delayAdvance(Delay *delay)
{
	delay->samples[delay->start] = delay->next;

	delay->start++;
	if (delay->start >= delay->capacity)
	{
		delay->start -= delay->capacity;
	}
}
