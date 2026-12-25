#include "junction.h"
#include "constants.h"
#include <math.h>

// TODO: Redundant if the calculations use area.
float getLabiumHoleEffectiveRadius(float width, float length)
{
	float area = width * length;
	return sqrtf(area / M_PI);
}

float getCircleArea(float radius)
{
	return M_PI * radius * radius;
}

// TODO: Replace with areas and a factor.
float getAcousticAdmittance(float radius)
{
	// Directly proportional to the bore/hole area.
	return getCircleArea(radius) / (speedOfSound * densityOfAir);
}

void getJunctionWeights(
	size_t num,
	float const radii[],
	float weights[]
)
{
	float admittances[num];
	for (size_t i = 0; i < num; ++i)
	{
		admittances[i] = getAcousticAdmittance(radii[i]);
	}

	float admittanceSum = 0;
	for (size_t i = 0; i < num; ++i)
	{
		admittanceSum += admittances[i];
	}

	// Each weight is the branch's share of total area.
	for (size_t i = 0; i < num; ++i)
	{
		weights[i] = admittances[i] / admittanceSum;
	}
}

void getJunctionScatter(
	size_t num,
	float const weights[],
	float const pressuresIn[],
	float pressuresOut[]
)
{
	// The average incoming pressure in the junction is the weighted sum of the incoming waves.
	// `weights` add up to 1.
	float incomingAverage = 0.0f;
	for (size_t i = 0; i < num; ++i)
	{
		incomingAverage += pressuresIn[i] * weights[i];
	}

	// Total junction pressure is 2x the average incoming wave because P = in + out.
	float pressure = 2.0f * incomingAverage;

	// Each branch's outgoing wave is the difference between the total junction pressure and the wave that just arrived from that branch.
	for (size_t i = 0; i < num; ++i)
	{
		pressuresOut[i] = pressure - pressuresIn[i];
	}
}
