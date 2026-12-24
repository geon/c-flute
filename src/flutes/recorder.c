#include "constants.h"
#include "junction.h"
#include "opening.h"
#include "tube.h"
#include <stddef.h>

typedef struct
{

} WaveGuideGraph;

const size_t numToneHoles = 8;

typedef char Figering[8];

// o: open
// x: covered
// h: half
const Figering fingerings[] = {
	// c5
	"xxxxxxxx",
	// d5
	"xxxxxxxo",
	// e5
	"xxxxxxoo",
	// f5
	"xxxxxoox",
	// g5
	"xxxxoooo",
	// a5
	"xxxooooo",
	// b5
	"xxoooooo",
	// c6
	"xoxooooo",
	// d6
	"ooxooooo",
	// e6
	"hxxxxxoo",
	// f6
	"hxxxxoxo"
};

typedef struct
{
	Opening plenum;
	Opening toneHoles[numToneHoles];
	Opening bell;
} Recorder;

void recorderInit(Recorder *flute, int sampleRate)
{
	for (int index = 0; index < numToneHoles; ++index)
	{
		Opening *hole = &flute->toneHoles[index];
		openingInit(hole, 0.0025f, sampleRate, 0.0f, endCorrectionFactorFlanged);
	}

	Tube bore;
	tubeInit(&bore, sampleRate, 0.0075f, a, b);
}
