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
	// float radius,
	float length
)
{
	// tube->radius = radius;

	float waveTravelTime = length / speedOfSound;
	size_t numSamples = sampleRate * waveTravelTime;

	tubeInitSamples(tube, numSamples);
}

void tubeDeinit(Tube *tube)
{
	delayDeinit(&tube->a.delay);
	delayDeinit(&tube->b.delay);
}

void tubeAdvance(Tube *tube)
{
	delayAdvance(&tube->a.delay);
	delayAdvance(&tube->b.delay);
}

float halfTubePeek(const HalfTube *half)
{
	return delayPeek(&half->twin->delay);
}

void halfTubeWrite(HalfTube *half, float sample)
{
	delayWrite(&half->delay, sample);
}
