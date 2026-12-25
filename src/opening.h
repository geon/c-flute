#pragma once

typedef struct
{
	// Simulation parameters, calculated from hole area.
	float feedforward; // 1-pole low-pass feedforward
	float feedback; // 1-pole low-pass feedback

	// Simulation state.
	float filterState; // 1-pole filter memory
	float prevEscapingFlow; // Differentiator memory for radiation output
	float reflectedPressure; // 1-sample round-trip memory (~3.9 mm wall at 44.1 kHz)

	float openness; // 0-1
} Opening;

void openingInit(
	Opening *boundary,
	float openingArea,
	int sampleRate,
	float endCorrectionFactor
);

// TODO: Only the affected properties should to be returned.
typedef struct
{
	Opening opening;
	float radiatedPressure;
} OpeningResult;

OpeningResult openingProcess(
	const Opening *boundary,
	float incidentPressure
);
