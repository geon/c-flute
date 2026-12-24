typedef float Sample;

enum SourceType
{
	SourceType_Delay
};

typedef union Source
{
	enum SourceType type;
	Delay *delay;
	// Generator *generator;
} Source;

typedef struct Delay
{
	Sample *samples;
	size_t capacity;

	// TODO: Replace with one common fraction.
	float start;
	float length;

	Source source;
} Delay;

// typedef struct ToneHole
// {
// 	float diameter;
// } Delay;

Sample scatterToneHole(Sample sample, float diameter)
{
	float factor = 0.9;
	result.transmission = factor * sample;
	result.reflection = (1 - factor) * sample * -1;
	return result;
}

// Moves both start and end. No explicit pop.
void delayPush(Delay *delay, Sample sample)
{
	delay->start--;
	if (delay < 0)
	{
		delay += delay->capacity;
	}
	delay->samples[(int)delay->start];
}

Sample delaySample(const Delay *const delay, const float position)
{
	int floored = floor(position);
	float fraction = position - floored;

	int a = delay->samples[floored];
	int b = delay->samples[floored + 1];

	return (a * (1 - fraction)) + (b * fraction);
}