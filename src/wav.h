#pragma once

#include <stddef.h>
#include <stdint.h>

// Writes mono float samples in [-1.0, 1.0] as a 16-bit PCM WAV file.
// Returns 0 on success, -1 on error.
int writeWav(
	const char *path,
	const float *samples,
	size_t numSamples,
	uint32_t sampleRate
);
