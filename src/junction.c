#include "junction.h"
#include "constants.h"
#include <math.h>

// TODO: Redundant if the calculations use area.
float getLabiumHoleEffectiveRadius(float width, float length)
{
	float area = width * length;
	return sqrtf(area / M_PI);
}

// TODO: Replace with areas and a factor.
float getAcousticAdmittance(float radius)
{
	// Directly proportional to the bore/hole area.
	return M_PI * radius * radius / (speedOfSound * densityOfAir);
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

	for (size_t i = 0; i < num; ++i)
	{
		// TODO: Make the weights add up to 1. The 2 is just an optimization.
		weights[i] = 2 * admittances[i] / admittanceSum;
	}
}

void getJunctionScatter(
	size_t num,
	float const weights[],
	float const pressuresIn[],
	float pressuresOut[]
)
{
	// The total pressure in the junction is the weighted sum of the incoming waves.
	float pressure = 0;
	for (size_t i = 0; i < num; ++i)
	{
		pressure += pressuresIn[i] * weights[i];
	}

	// Each branch's outgoing wave is the difference between the total junction pressure and the wave that just arrived from that branch.
	for (size_t i = 0; i < num; ++i)
	{
		pressuresOut[i] = pressure - pressuresIn[i];
	}
}
