#include "gs_ordering.h"

void gsSortPolygon(u32 *p, OrderingTable *table, u16 depth) {
    u32 *out = gGsPacket;
    int size = 4;
    int code = ((u8 *)p)[7];
    int gouraud = code & 16;
    int quad = code & 8;
    int textured = code & 4;

    out[1] = p[1];
    ((s16 *)out)[4] = ((s16 *)p)[4] + gGsOffsetX;
    ((s16 *)out)[5] = ((s16 *)p)[5] + gGsOffsetY;
    if (textured) {
        out[3] = p[3];
        p++;
        out++;
        size++;
    }
    if (gouraud) {
        out[3] = p[3];
        p++;
        out++;
        size++;
    }
    ((s16 *)out)[6] = ((s16 *)p)[6] + gGsOffsetX;
    ((s16 *)out)[7] = ((s16 *)p)[7] + gGsOffsetY;
    if (textured) {
        out[4] = p[4];
        p++;
        out++;
        size++;
    }
    if (gouraud) {
        out[4] = p[4];
        p++;
        out++;
        size++;
    }
    ((s16 *)out)[8] = ((s16 *)p)[8] + gGsOffsetX;
    ((s16 *)out)[9] = ((s16 *)p)[9] + gGsOffsetY;
    if (textured) {
        out[5] = p[5];
        p++;
        out++;
        size++;
    }
    if (quad) {
        if (gouraud) {
            out[5] = p[5];
            p++;
            out++;
            size++;
        }
        ((s16 *)out)[10] = ((s16 *)p)[10] + gGsOffsetX;
        ((s16 *)out)[11] = ((s16 *)p)[11] + gGsOffsetY;
        size++;
        if (textured) {
            out[6] = p[6];
            size++;
        }
    }
    gGsPacket = gsLinkPrimitive(gGsPacket, table, depth, size);
}
