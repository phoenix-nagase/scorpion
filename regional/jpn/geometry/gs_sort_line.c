#include "gs_ordering.h"
extern u16 gGsBufferIndex, gGsCenter, gGsCenterY, gGsClipBaseX[], gGsClipBaseY[];

void GsSortLine(Primitive *p, OrderingTable *table, u32 depth) {
    int buffer, dx, dy;
    DrawPacket *draw;
    u32 *packet;
    int attr = p->attribute;

    if (attr < 0) {
        return;
    }
    buffer = !gGsBufferIndex;
    dx = gGsCenter + gGsClipBaseX[buffer];
    dy = gGsCenterY + gGsClipBaseY[buffer];
    packet = gGsPacket;
    draw = (DrawPacket *)(packet + 1);
    draw->r = p->r;
    draw->g = p->g;
    draw->b = p->b;
    draw->code = 0x40 | ((attr >> 29) & 2);
    draw->x = dx + p->x;
    draw->y = dy + p->y;
    draw->x1 = dx + p->x1;
    draw->y1 = dy + p->y1;
    gGsPacket = gsLinkPrimitive(packet, table, depth, 3);
}
