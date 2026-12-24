#pragma once

typedef struct
{
	// Simulation parameters, calculated from hole radius.
	float feedforward; // 1-pole low-pass feedforward
	float feedback;	   // 1-pole low-pass feedback

	// Simulation state.
	float filterState;		// 1-pole filter memory
	float prevEscapingFlow; // Differentiator memory for radiation output

	float openness; // 0-1
} Opening;

void openingInit(
	Opening *boundary,
	float openingRadius,
	float sampleRate,
	float initialOpenness,
	float endCorrectionFactor
);

float openingProcess(
	Opening *boundary,
	float incidentPressure,
	float *reflectedPressure
);
