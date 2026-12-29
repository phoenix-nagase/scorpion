#ifndef GS_DIVIDE_H
#define GS_DIVIDE_H

#include "types.h"

typedef struct { s16 x, y, z, pad; } GsVector;
typedef struct { u8 r, g, b, code; } GsColor;
typedef struct { u8 u, v; u16 id; } GsUV;
typedef struct {
    GsVector pos;
    u32 uv, color;
    int screen, depth;
} GsCorner;
typedef struct {
    int division, width, height;
    u16 clut, page;
    GsColor color;
    void *ot;
    GsCorner corners[4];
} GsDivideWork;

int gsProjectTriangle(GsVector *, GsVector *, GsVector *, int *, int *, int *, int *, int *, int *);
int gsProjectQuad(GsVector *, GsVector *, GsVector *, GsVector *, int *, int *, int *, int *, int *, int *, int *);
void gsReadDepth3(int *, int *, int *);
void gsReadDepth4(int *, int *, int *, int *);
u8 *gsSplitF3(u8 *, GsDivideWork *, int, GsCorner *);
u8 *gsSplitF4(u8 *, GsDivideWork *, int, GsCorner *);
u8 *gsSplitG3(u8 *, GsDivideWork *, int, GsCorner *);
u8 *gsSplitG4(u8 *, GsDivideWork *, int, GsCorner *);
u8 *gsSplitFT3(u8 *, GsDivideWork *, int, GsCorner *);
u8 *gsSplitFT4(u8 *, GsDivideWork *, int, GsCorner *);
u8 *gsSplitGT3(u8 *, GsDivideWork *, int, GsCorner *);
u8 *gsSplitGT4(u8 *, GsDivideWork *, int, GsCorner *);

#endif
