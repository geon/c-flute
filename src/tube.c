#include "constants.h"
#include "delay.h"

typedef struct
{
	float radius;
	Delay ab;
	Delay ba;
} Tube;

void tubeInitSamples(
	Tube *tube,
	size_t numSamples
)
{
	delayInit(&tube->ab, numSamples);
	delayInit(&tube->ba, numSamples);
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
