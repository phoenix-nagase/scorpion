#ifndef GS_BATCH_H
#define GS_BATCH_H

#include "gs_divide.h"

extern int gGsFlag30;
typedef struct { int count; u32 *origin; u32 offset; } GsOT;
int gsProjectDoubleSided(GsVector *, GsVector *, GsVector *, int *, int *, int *, int *, int *);
int gsProjectLitTriangle(GsVector *, GsVector *, GsVector *, GsVector *, GsVector *, GsVector *, void *,
            int *, int *, int *, void *, void *, void *, int *, int *);
int gsProjectFogTriangle(GsVector *, GsVector *, GsVector *, GsVector *, GsVector *, GsVector *, void *,
            int *, int *, int *, void *, void *, void *, int *, int *);
void gsLightOne(GsVector *, void *, void *);
void gsFogOne(GsVector *, void *, int, void *);
void gsLightThree(GsVector *, GsVector *, GsVector *, void *, void *, void *, void *);
void gsFogThree(GsVector *, GsVector *, GsVector *, void *, int, void *, void *, void *);

#endif
