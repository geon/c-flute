#pragma once
#include "junction-3-way.h"
#include "opening.h"

typedef struct
{
	Opening opening;
	Tube holeTube;
	Junction3Way junction;
} ToneHole;
