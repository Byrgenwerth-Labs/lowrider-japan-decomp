// const.c -- vectors and a matrix that are needed again and again

#include "common.h"

// The gap in front of it shows the alignment, which VU0 needs to load a vector. The others are aligned as well, but would be without a word
const float fvOne[4] __attribute__((aligned(16))) = { 1.0f, 1.0f, 1.0f, 1.0f };
const float fvZero[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
const float fvHalf[4] = { 0.5f, 0.5f, 0.5f, 0.5f };
const float matUNIT[4][4] = {
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f }
};
