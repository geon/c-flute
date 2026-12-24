#include "delay.h"

void delayInit(Delay *delay, size_t length)
{
	delay->capacity = length;
	delay->length = length;
	delay->samples = malloc(length * sizeof(float));
	delay->start = 0;

	for (int index = 0; index < length; ++index)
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

// Moves both start and end. No explicit pop.
float delayPush(Delay *delay, float sample)
{
	float oldest = delay->samples[delay->start];

	delay->start++;
	if (delay->start >= delay->capacity)
	{
		delay->start -= delay->capacity;
	}

	delay->samples[(delay->start + delay->length) % delay->capacity] = sample;

	return oldest;
}
