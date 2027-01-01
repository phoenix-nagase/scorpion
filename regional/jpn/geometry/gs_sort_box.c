/* FAKE(asm): keep the draw command and buffer coordinates live together */
#define K(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#include "gs_ordering.h"
extern u16 gGsBufferIndex, gGsCenter, gGsCenterY, gGsClipBaseX[], gGsClipBaseY[];

void gsSortBox(Primitive *p, OrderingTable *table, u32 depth) {
    register int buffer __asm__("$5");
    register int mode __asm__("$3");
    register int command __asm__("$4");
    register int bits __asm__("$2");
    register int xbase __asm__("$8");
    register int dx __asm__("$6"), dy __asm__("$7");
    DrawPacket *draw;
    register u32 *packet __asm__("$4");
    int attr = p->attribute;

    if (attr < 0) return;
    command = 0xE1000200; K(command);
    mode = (attr >> 17) & 0x180; K(mode);
    bits = (attr >> 23) & 0x60; K(bits);
    bits |= command; K(bits);
    buffer = gGsBufferIndex; K(buffer);
    packet = gGsPacket; K(packet);
    dx = gGsCenter; K(dx);
    dy = gGsCenterY; K(dy);
    buffer = !buffer; K(buffer);
    xbase = gGsClipBaseX[buffer]; K(xbase);
    buffer = gGsClipBaseY[buffer]; K(buffer);
    mode |= bits; K(mode);
    packet[1] = mode;
    dx += xbase;
    dy += buffer;
    draw = (DrawPacket *)(packet + 2);
    draw->r = p->r;
    draw->g = p->g;
    draw->b = p->b;
    draw->code = 0x60 | ((attr >> 29) & 2);
    dx += (u16)p->x;
    draw->x = dx;
    dy += (u16)p->y;
    draw->y = dy;
    draw->x1 = p->x1;
    draw->y1 = p->y1;
    gGsPacket = gsLinkPrimitive(packet, table, depth, 4);
}
