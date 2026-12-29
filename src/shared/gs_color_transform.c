#include "types.h"

typedef struct {
    s16 m[3][3];
    int t[3];
} GsAxisMatrix;

extern GsAxisMatrix gGsColorTransform;
void gsLoadColorMatrix(GsAxisMatrix *);

void gsSetColorTransform(GsAxisMatrix *matrix) {
    gGsColorTransform = *matrix;
    gsLoadColorMatrix(matrix);
}

void gsGetColorTransform(GsAxisMatrix *matrix) {
    *matrix = gGsColorTransform;
}
