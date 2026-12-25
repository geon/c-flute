#include "tube.h"
#include "constants.h"

void tubeInitSamples(
	Tube *tube,
	size_t numSamples
)
{
	delayInit(&tube->a.delay, numSamples);
	delayInit(&tube->b.delay, numSamples);

	tube->a.twin = &tube->b;
	tube->b.twin = &tube->a;
}

void tubeInit(
	Tube *tube,
	int sampleRate,
	float radius,
	float length
)
{
	tube->radius = radius;

	float waveTravelTime = length / speedOfSound;
	size_t numSamples = sampleRate * waveTravelTime;

	tubeInitSamples(tube, numSamples);
}
