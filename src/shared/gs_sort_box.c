#include "gs_ordering.h"

void gsSortBox(Primitive *p, OrderingTable *table, u16 depth) {
    DrawPacket *draw;
    u32 *packet;
    int attr = p->attribute;

    if (attr < 0) {
        return;
    }
    packet = gGsPacket;
    packet[1] = 0xE1000200 | ((attr >> 17) & 0x180) | ((attr >> 23) & 0x60);
    draw = (DrawPacket *)(packet + 2);
    draw->r = p->r;
    draw->g = p->g;
    draw->b = p->b;
    draw->code = 0x60 | ((attr >> 29) & 2);
    draw->x = p->x + gGsOffsetX;
    draw->y = p->y + gGsOffsetY;
    draw->x1 = p->x1;
    draw->y1 = p->y1;
    gGsPacket = gsLinkPrimitive(packet, table, depth, 4);
}
