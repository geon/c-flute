#include "fft.h"
#include "test/test.h"
#include <math.h>

void fftTest()
{
	beginTest("findPeakFrequency");
	{
		const int n = 1024 * 64;
		float sample_rate = 44100.0;
		float audio[n];

		// Generate a 440 Hz (A4) audio tone
		for (int t = 0; t < n; t++)
		{
			audio[t] = sin(2.0 * M_PI * 440.0 * t / sample_rate);
		}

		float peakFrequency = findPeakFrequency(audio, n, sample_rate);

		assertFloat("440 sine", peakFrequency, 440, 0.1);
	}
	endTest();
}
