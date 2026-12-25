#include "test.h"
#include "../constants.h"
#include "../end-hole.h"
#include "../junction.h"

void testFluteInit(TestFlute *flute, int sampleRate)
{
	const float boreCrossSectionArea = getCircleArea(0.0075f);
	const float holeArea = getCircleArea(0.0045f);

	tubeInit(&flute->upperBore, sampleRate, 0.16f);
	tubeInit(&flute->lowerBore, sampleRate, 0.16f);

	endHoleInit(&flute->mouth, &flute->upperBore.a, boreCrossSectionArea, getRectangleArea(0.005f, 0.005f), endCorrectionFactorRectangle, sampleRate);
	endHoleInit(&flute->bell, &flute->lowerBore.b, boreCrossSectionArea, boreCrossSectionArea, endCorrectionFactorUnflanged, sampleRate);

	toneHoleInit(
		&flute->hole,
		&flute->upperBore.b,
		&flute->lowerBore.a,
		boreCrossSectionArea,
		boreCrossSectionArea,
		holeArea,
		sampleRate
	);
}

void testFluteDeinit(TestFlute *flute)
{
	tubeDeinit(&flute->upperBore);
	tubeDeinit(&flute->lowerBore);
}

float testFluteStep(
	TestFlute *flute,
	float excitation
)
{
	float radiated = 0.0f;
	radiated += endHoleStep(&flute->mouth, excitation);
	radiated += endHoleStep(&flute->bell, 0.0f);
	radiated += toneHoleStep(&flute->hole);

	tubeAdvance(&flute->upperBore);
	tubeAdvance(&flute->lowerBore);

	return radiated;
}
