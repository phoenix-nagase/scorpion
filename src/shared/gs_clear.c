#include "types.h"

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y, w, h;
} ClearPacket;

extern u16 gGsBufferIndex;
extern s16 gGsScreenHeight, gGsScreenWidth;
extern s16 gGsBufferX[], gGsBufferY[];
extern ClearPacket gGsClearPackets[];
void AddPrim(void *, void *);

void gsSortClear(u8 r, u8 g, u8 b, void **ot) {
    gGsClearPackets[gGsBufferIndex].r = r;
    gGsClearPackets[gGsBufferIndex].g = g;
    gGsClearPackets[gGsBufferIndex].b = b;
    gGsClearPackets[gGsBufferIndex].x = gGsBufferX[gGsBufferIndex];
    gGsClearPackets[gGsBufferIndex].y = gGsBufferY[gGsBufferIndex];
    gGsClearPackets[gGsBufferIndex].h = gGsScreenHeight;
    gGsClearPackets[gGsBufferIndex].w = gGsScreenWidth;
    AddPrim(ot[4], &gGsClearPackets[gGsBufferIndex]);
}
