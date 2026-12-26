#include <complex.h>
#include <math.h>
#include <stddef.h>
// #include <stdio.h>

// Internal recursive radix-2 FFT
static void fft_rec(float complex *x, int n)
{
	if (n <= 1)
		return;

	float complex even[n / 2], odd[n / 2];
	for (int i = 0; i < n / 2; i++)
	{
		even[i] = x[2 * i];
		odd[i] = x[2 * i + 1];
	}

	fft_rec(even, n / 2);
	fft_rec(odd, n / 2);

	for (int k = 0; k < n / 2; k++)
	{
		float angle = -2.0 * M_PI * k / n;
		float complex t = (cos(angle) + I * sin(angle)) * odd[k];
		x[k] = even[k] + t;
		x[k + n / 2] = even[k] - t;
	}
}

// Public audio wrapper: takes N real samples, fills N/2 magnitudes
void audio_fft(const float *samples, float *magnitudes, int n)
{
	float complex buf[n];
	for (int i = 0; i < n; i++)
	{
		buf[i] = samples[i]; // Imaginary part automatically set to 0
	}

	fft_rec(buf, n);

	for (int k = 0; k < n / 2; k++)
	{
		magnitudes[k] = cabs(buf[k]);
	}
}

float findPeakFrequency(float samples[], size_t numSamples, size_t sampleRate)
{
	float mags[numSamples / 2];

	audio_fft(samples, mags, numSamples);

	// Find peak frequency (skip bin 0 DC offset)
	size_t peak_k = 1;
	for (size_t k = 1; k < numSamples / 2; k++)
	{
		if (mags[k] > mags[peak_k])
		{
			peak_k = k;
		}
	}

	return (float)peak_k * (float)sampleRate / (float)numSamples;
}
