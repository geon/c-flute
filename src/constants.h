#pragma once

#include <stddef.h>

static const size_t sampleRateDefault = 44100;

// m/s
static const float speedOfSound = 343.0f;

// kg/m³
static const float densityOfAir = 1.2f;

// For the bell.
static const float endCorrectionFactorUnflanged = 0.6133f;

// For the note hole.
static const float endCorrectionFactorFlanged = 0.8216f;

// For the labium.
static const float endCorrectionFactorRectangle = 0.8f;
