#ifndef ROTATION_TYPES_H
#define ROTATION_TYPES_H
#include "types.h"

int rcos(int);
int rsin(int);

typedef struct {
    s16 m[3][3];
} Matrix3;

#define Q(a, b) ((a) * (b) >> 12)
#endif
