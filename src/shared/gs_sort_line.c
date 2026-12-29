#include "gs_ordering.h"

void GsSortLine(Primitive *p, OrderingTable *table, u16 depth) {
    DrawPacket *draw;
    u32 *packet;
    int attr = p->attribute;

    if (attr < 0) {
        return;
    }
    packet = gGsPacket;
    draw = (DrawPacket *)(packet + 1);
    draw->r = p->r;
    draw->g = p->g;
    draw->b = p->b;
    draw->code = 0x40 | ((attr >> 29) & 2);
    draw->x = p->x + gGsOffsetX;
    draw->y = p->y + gGsOffsetY;
    draw->x1 = p->x1 + gGsOffsetX;
    draw->y1 = p->y1 + gGsOffsetY;
    gGsPacket = gsLinkPrimitive(packet, table, depth, 3);
}
