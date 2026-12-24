#include "constants.h"
#include "delay.h"
#include "opening.h"

typedef struct
{
	float radius;
	Opening *a;
	Opening *b;
	Delay ab;
	Delay ba;
} Tube;

void tubeInit(
	Tube *tube,
	int sampleRate,
	float radius,
	float length,
	Opening *a,
	Opening *b
)
{
	tube->radius = radius;
	tube->a = a;
	tube->b = b;

	float waveTravelTime = length / speedOfSound;
	size_t numSamples = sampleRate * waveTravelTime;

	delayInit(&tube->ab, numSamples);
	delayInit(&tube->ba, numSamples);
}
