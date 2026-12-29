#include "gs_ordering.h"

void DrawOTag(u32 *);

void gsSetWorkBase(u32 *packet) {
    gGsPacket = packet;
}

void gsDrawOT(OrderingTable *table) {
    DrawOTag(table->top);
}
