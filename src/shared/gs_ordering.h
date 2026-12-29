#include "types.h"

typedef struct {
    int bits;
    u32 *tags;
    int offset, point;
    u32 *top;
} OrderingTable;

typedef struct {
    int attribute;
    s16 x, y, x1, y1;
    u8 r, g, b;
} Primitive;

typedef struct {
    u8 r, g, b, code;
    s16 x, y, x1, y1;
} DrawPacket;

extern s16 gGsOffsetX, gGsOffsetY;
extern u32 *gGsPacket;
u32 *gsLinkPrimitive(u32 *, OrderingTable *, u16, int);
