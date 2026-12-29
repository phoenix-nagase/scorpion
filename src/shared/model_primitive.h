#ifndef MODEL_PRIMITIVE_H
#define MODEL_PRIMITIVE_H

#include "model.h"

typedef struct {
    s16 x, y, z, pad;
} TmdVector;

typedef struct {
    u32 code;
    struct { u8 r, g, b, pad; } color[4];
    u16 page, clut;
    struct { u8 u, v; } uv[4];
    TmdVector vertex[4], normal[4];
    TmdVector *vertices, *normals;
    u16 vertexIndex[4], normalIndex[4];
} TmdPrimitive;

int decodeTmdPrimitive(u8 *, TmdPrimitive *);

#endif
