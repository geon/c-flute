#pragma once

#include "delay.h"

// Fractional sample delay using an optional integer Delay plus a 1st-order
// all-pass filter for the remainder. An all-pass filter keeps unit gain at all
// frequencies so waves do not lose energy inside the bore feedback loop.
typedef struct
{
	Delay delay; // used only when length >= 1.5 samples (samples == NULL otherwise)

	// All-pass filter coefficient, calculated from the fractional delay.
	float coefficient;

	// All-pass filter memory.
	float prevInput;
	float prevOutput;
} FractionalDelay;

void fractionalDelayInit(FractionalDelay *delay, float length);
void fractionalDelayDeinit(FractionalDelay *delay);
float fractionalDelayStep(FractionalDelay *delay, float sample);
