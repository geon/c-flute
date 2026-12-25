#pragma once
#include "tube.h"

typedef struct
{
	// Simulation parameters, calculated from hole radius.
	float feedforward; // 1-pole low-pass feedforward
	float feedback; // 1-pole low-pass feedback

	// Simulation state.
	float filterState; // 1-pole filter memory
	float prevEscapingFlow; // Differentiator memory for radiation output
	float reflectedPressure; // 1-sample round-trip memory (~3.9 mm wall at 44.1 kHz)

	float openness; // 0-1

	Tube *tube;
	TubeEnd tubeEnd;
} Opening;

void openingInit(
	Opening *boundary,
	float openingRadius,
	int sampleRate,
	float endCorrectionFactor
);

float openingProcess(
	Opening *boundary,
	float incidentPressure,
	float *reflectedPressure
);
