#include "gs_ordering.h"

void gsInitGeometry(void);
void gsSetBackColor(int, int, int);
void gsSetGeometryOffset(int, int);

void gsResetGraphics(void) {
    gsInitGeometry();
    gsSetBackColor(0, 0, 0);
    gsSetGeometryOffset(0, 0);
    gGsOffsetY = 0;
    gGsOffsetX = 0;
}

void ClearOTagR(u32 *, int);

void gsClearOT(u16 offset, u16 point, OrderingTable *table) {
    table->offset = offset;
    table->point = point;
    table->top = table->tags + (1 << table->bits) - 1;
    ClearOTagR(table->tags, 1 << table->bits);
}
