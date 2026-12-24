#include "constants.h"

typedef struct
{
	// Simulation parameters, calculated from hole radius.
	float feedforward; // 1-pole low-pass feedforward
	float feedback;	   // 1-pole low-pass feedback

	// Simulation state.
	float filterState;		// 1-pole filter memory
	float prevEscapingFlow; // Differentiator memory for radiation output

	float openness; // 0.0f (rigid closed wall) to 1.0f (open end)
} Opening;

void openingInit(
	Opening *boundary,
	float openingRadius,
	float sampleRate,
	float initialOpenness,
	float endCorrectionFactor
)
{
	// The wave travels a short distance outside the hole before being reflected back.
	// This happens because the area of the wave front can't grow to infinity instantly.

	// The extra distance. Both ways, so 2x.
	float endCorrectionLength = endCorrectionFactor * openingRadius * 2.0f;
	// The travel time.
	float endCorrectionTime = endCorrectionLength / speedOfSound;
	// The number of samples.
	float endCorrectionNumSamples = sampleRate * endCorrectionTime;

	boundary->feedforward = 1.0f / (1.0f + endCorrectionNumSamples);
	boundary->feedback = (1.0f - endCorrectionNumSamples) / (1.0f + endCorrectionNumSamples);

	boundary->filterState = 0.0f;
	boundary->prevEscapingFlow = 0.0f;

	boundary->openness = initialOpenness;
}

float openingProcessReflection(
	Opening *boundary,
	float incidentPressure
)
{
	float filteredPressure =
		boundary->feedforward * incidentPressure +
		boundary->filterState;

	boundary->filterState =
		boundary->feedforward * incidentPressure -
		boundary->feedback * filteredPressure;

	return filteredPressure;
}

float openingProcessRadiatedPressure(
	Opening *boundary,
	float escapingFlow
)
{
	// Calculate the derivative.
	float radiatedPressure = escapingFlow - boundary->prevEscapingFlow;
	boundary->prevEscapingFlow = escapingFlow;

	return radiatedPressure;
}

// At an open tube end, wavelengths much larger than the tube's radius reflect
// back into the hole, while wavelengths smaller than the radius radiate out.
// Returns radiated pressure.
float openingProcess(
	Opening *boundary,
	float incidentPressure,
	float *reflectedPressure
)
{
	float openIncident = boundary->openness * incidentPressure;
	float openReflection = -openingProcessReflection(boundary, openIncident);
	float closedReflection = (1.0f - boundary->openness) * incidentPressure;

	*reflectedPressure = closedReflection + openReflection;

	float escapingpressure = openIncident + openReflection;

	// The flow is *proportional* to the pressure. The scaling factor isn't that important.
	float escapingFlow = escapingpressure;

	return openingProcessRadiatedPressure(boundary, escapingFlow);
}
