#include "fractional-delay.h"
#include <math.h>

void fractionalDelayInit(FractionalDelay *delay, float length)
{
	// Keep the all-pass fraction in [0.5, 1.5) so its pole stays well inside
	// the unit circle (avoiding the unstable edge near 0.0).
	size_t integerLength = 0;
	float fraction = length;

	if (length >= 1.5f)
	{
		integerLength = (size_t)floorf(length - 0.5f);
		fraction = length - (float)integerLength;
	}

	if (integerLength > 0)
	{
		delayInit(&delay->delay, integerLength);
	}
	else
	{
		delay->delay = (Delay){0};
	}

	// 1st-order Thiran all-pass coefficient for a low-frequency delay of `fraction` samples.
	delay->coefficient = (1.0f - fraction) / (1.0f + fraction);
	delay->prevInput = 0.0f;
	delay->prevOutput = 0.0f;
}

void fractionalDelayDeinit(FractionalDelay *delay)
{
	if (delay->delay.samples != NULL)
	{
		delayDeinit(&delay->delay);
	}

	delay->coefficient = 0.0f;
	delay->prevInput = 0.0f;
	delay->prevOutput = 0.0f;
}

float fractionalDelayStep(FractionalDelay *delay, float sample)
{
	float input = sample;
	if (delay->delay.samples != NULL)
	{
		input = delayPeek(&delay->delay);
		delayWrite(&delay->delay, sample);
		delayAdvance(&delay->delay);
	}

	// y[n] = a * x[n] + x[n - 1] - a * y[n - 1]
	float output =
		delay->coefficient * input +
		delay->prevInput -
		delay->coefficient * delay->prevOutput;

	delay->prevInput = input;
	delay->prevOutput = output;

	return output;
}
