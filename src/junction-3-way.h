#pragma once

#include "tube.h"

typedef struct
{
	struct
	{
		Tube *tube;
		TubeEnd tubeEnd;
	} tubes[3];
} Junction3Way;
