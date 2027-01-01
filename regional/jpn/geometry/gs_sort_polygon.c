#include "gs_ordering.h"
extern u16 gGsBufferIndex, gGsCenter, gGsCenterY, gGsClipBaseX[], gGsClipBaseY[];

/* FAKE(asm): preserve packet pointer and size registers */
void gsSortPolygon(u32 *input, OrderingTable *table, u16 depth) {
    register u32 *p __asm__("$9") = input;
    int buffer = !gGsBufferIndex;
    register int dx __asm__("$5") = gGsCenter + gGsClipBaseX[buffer];
    register int dy __asm__("$8") = gGsCenterY + gGsClipBaseY[buffer];
    register u32 *out __asm__("$10") = gGsPacket;
    register int size __asm__("$11") = 4;
    int code = ((u8 *)p)[7];
    int gouraud = code & 16;
    int quad = code & 8;
    int textured = code & 4;

    out[1] = p[1];
    ((s16 *)out)[4] = dx + ((s16 *)p)[4];
    ((s16 *)out)[5] = dy + ((s16 *)p)[5];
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
    ((s16 *)out)[6] = dx + ((s16 *)p)[6];
    ((s16 *)out)[7] = dy + ((s16 *)p)[7];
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
    ((s16 *)out)[8] = dx + ((s16 *)p)[8];
    ((s16 *)out)[9] = dy + ((s16 *)p)[9];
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
        ((s16 *)out)[10] = dx + ((s16 *)p)[10];
        ((s16 *)out)[11] = dy + ((s16 *)p)[11];
        size++;
        if (textured) {
            out[6] = p[6];
            size++;
        }
    }
    __asm__ volatile("" : : "r"(dx), "r"(dy)); /* FAKE(asm): retain offsets through the final vertex */
    gGsPacket = gsLinkPrimitive(gGsPacket, table, depth, size);
}
