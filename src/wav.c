#include "wav.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static void writeLe16(uint8_t *dst, uint16_t value)
{
	dst[0] = (uint8_t)(value & 0xFFu);
	dst[1] = (uint8_t)((value >> 8) & 0xFFu);
}

static void writeLe32(uint8_t *dst, uint32_t value)
{
	dst[0] = (uint8_t)(value & 0xFFu);
	dst[1] = (uint8_t)((value >> 8) & 0xFFu);
	dst[2] = (uint8_t)((value >> 16) & 0xFFu);
	dst[3] = (uint8_t)((value >> 24) & 0xFFu);
}

static int16_t floatToPcm16(float sample)
{
	if (sample != sample)
	{
		return 0;
	}
	if (sample >= 1.0f)
	{
		return 32767;
	}
	if (sample <= -1.0f)
	{
		return -32767;
	}
	return (int16_t)(sample * 32767.0f);
}

// Writes mono float samples in [-1.0, 1.0] as a 16-bit PCM WAV file.
// Returns 0 on success, -1 on error.
int writeWav(
	const char *path,
	const float *samples,
	size_t numSamples,
	uint32_t sampleRate
)
{
	if (path == NULL || samples == NULL || sampleRate == 0)
	{
		return -1;
	}

	const uint16_t numChannels = 1;
	const uint16_t bitsPerSample = 16;
	const uint16_t blockAlign = (uint16_t)(numChannels * (bitsPerSample / 8));
	const uint32_t byteRate = sampleRate * blockAlign;

	if (numSamples > (size_t)((UINT32_MAX - 36u) / blockAlign))
	{
		return -1;
	}

	const uint32_t dataSize = (uint32_t)(numSamples * blockAlign);
	const uint32_t riffSize = 36u + dataSize;

	uint8_t header[44] = {
		'R',
		'I',
		'F',
		'F',
		0,
		0,
		0,
		0, // riffSize
		'W',
		'A',
		'V',
		'E',
		'f',
		'm',
		't',
		' ',
		16,
		0,
		0,
		0, // fmt chunk size (PCM)
		1,
		0, // audio format (1 = PCM)
		0,
		0, // numChannels
		0,
		0,
		0,
		0, // sampleRate
		0,
		0,
		0,
		0, // byteRate
		0,
		0, // blockAlign
		0,
		0, // bitsPerSample
		'd',
		'a',
		't',
		'a',
		0,
		0,
		0,
		0, // dataSize
	};

	writeLe32(header + 4, riffSize);
	writeLe16(header + 22, numChannels);
	writeLe32(header + 24, sampleRate);
	writeLe32(header + 28, byteRate);
	writeLe16(header + 32, blockAlign);
	writeLe16(header + 34, bitsPerSample);
	writeLe32(header + 40, dataSize);

	FILE *file = fopen(path, "wb");
	if (file == NULL)
	{
		return -1;
	}

	if (fwrite(header, sizeof(header), 1, file) != 1)
	{
		fclose(file);
		return -1;
	}

	uint8_t chunk[1024 * 2];
	size_t offset = 0;
	while (offset < numSamples)
	{
		size_t count = numSamples - offset;
		if (count > 1024)
		{
			count = 1024;
		}
		for (size_t i = 0; i < count; ++i)
		{
			int16_t pcm = floatToPcm16(samples[offset + i]);
			writeLe16(chunk + i * 2, (uint16_t)pcm);
		}
		if (fwrite(chunk, blockAlign, count, file) != count)
		{
			fclose(file);
			return -1;
		}
		offset += count;
	}

	if (fclose(file) != 0)
	{
		return -1;
	}

	return 0;
}
