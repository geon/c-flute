#pragma once

#include "../end-hole.h"
#include "../note.h"
#include "../tone-hole.h"
#include "../tube.h"
#include <stddef.h>

static const size_t numBoreSections = 9;
static const size_t numToneHoles = 8;

typedef struct
{
	EndHole mouth;
	EndHole bell;
	Tube boreSections[numBoreSections];
	ToneHole toneHoles[numToneHoles];
} RecorderFlute;

void recorderFluteInit(RecorderFlute *flute, int sampleRate);

void recorderFluteDeinit(RecorderFlute *flute);

float recorderFluteStep(
	RecorderFlute *flute,
	float excitation
);

void recorderFluteSetFingers(RecorderFlute *flute, Note note);
