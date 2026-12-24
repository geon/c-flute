#include "constants.h"
#include "wav.h"
#include <stddef.h>

int main()
{
	// "click"
	const size_t numSamples = 2;
	float samples[numSamples] = {0, 1};

	writeWav("gimme.wav", samples, numSamples, sampleRateDefault);

	return 0;
}
