#include "opening.h"
#include "constants.h"
#include "junction.h"

void openingInit(
	Opening *boundary,
	float openingArea,
	int sampleRate,
	float endCorrectionFactor
)
{
	// The wave travels a short distance outside the hole before being reflected back.
	// This happens because the area of the wave front can't grow to infinity instantly.

	// The extra distance. Both ways, so 2x.
	float endCorrectionLength = endCorrectionFactor * getCircleRadius(openingArea) * 2.0f;
	// The travel time.
	float endCorrectionTime = endCorrectionLength / speedOfSound;
	// The number of samples.
	float endCorrectionNumSamples = sampleRate * endCorrectionTime;

	boundary->feedforward = 1.0f / (1.0f + endCorrectionNumSamples);
	boundary->feedback = (1.0f - endCorrectionNumSamples) / (1.0f + endCorrectionNumSamples);

	boundary->filterState = 0.0f;
	boundary->prevEscapingFlow = 0.0f;
	boundary->reflectedPressure = 0.0f;

	// The bell and plenum holes stay open, so that's a reasonable default.
	boundary->openness = 1.0f;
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
OpeningResult openingProcess(
	const Opening *boundary,
	float incidentPressure
)
{
	Opening next = *boundary;

	float openIncident = next.openness * incidentPressure;
	float openReflection = -openingProcessReflection(&next, openIncident);
	float closedReflection = (1.0f - next.openness) * incidentPressure;

	next.reflectedPressure = closedReflection + openReflection;

	float escapingpressure = openIncident + openReflection;

	// The flow is *proportional* to the pressure. The scaling factor isn't that important.
	float escapingFlow = escapingpressure;

	float radiatedPressure = openingProcessRadiatedPressure(&next, escapingFlow);

	return (OpeningResult){
		.opening = next,
		.radiatedPressure = radiatedPressure
	};
}
