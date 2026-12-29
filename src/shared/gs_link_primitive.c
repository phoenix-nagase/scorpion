#include "gs_ordering.h"

extern char gGsDepthWarning[];
void bootPrintf(char *, ...);

u32 *gsLinkPrimitive(u32 *packet, OrderingTable *table, u16 depth, int length) {
    int index = depth - table->offset;
    u32 *tag;
    int offset;

    if (index < 0) {
        bootPrintf(gGsDepthWarning);
    }
    tag = table->tags + index;
    offset = ((length & 255) * 4 + 4);
    __asm__("" : : "r"(offset)); /* FAKE(asm): compute byte advance before linking the packet */
    *packet = *tag;
    ((u8 *)packet)[3] = length;
    *tag = (u32)packet;
    ((u8 *)tag)[3] = 0;
    return (u32 *)((u8 *)packet + offset);
}
