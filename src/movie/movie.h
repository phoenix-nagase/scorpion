#ifndef MOVIE_H
#define MOVIE_H

#include "gpu.h"

typedef struct { u8 mode[2][4]; } MovieMix;

typedef struct MovieDisplay {
    int input;
    int output, ready;
    GpuRect buffers[2];
    GpuRect slice;
} MovieDisplay;

extern MovieDisplay gMovieDisplay;

enum {
    MOVIE_INPUT_WORDS = 0x28000 / sizeof(u32),
    MOVIE_OUTPUT_WORDS = 24 * 240,
    MOVIE_RING_SECTORS = 32,
    MOVIE_RING_WORDS = MOVIE_RING_SECTORS * 2048 / sizeof(u32)
};

#endif
