#include "launcher.h"

extern u32 gTags[][2];
extern u32 *gTable0[2], *gTable1[2], **gHead0;
void ClearOTag(u32 *, int);

void setupTables(void) {
    unsigned i;
    for (i = 0; i < 2; ++i)
        ClearOTag(gTags[i], 2);

    gBufferIndex = 0;
    gActiveBuffer = &gBuffers[0];
    gTable0[0] = gTags[0];
    gTable1[0] = gTags[1];
    gHead0 = gTable0;
    gTableHeads[1] = gTable1;
    gOrderingCursor = gTags[0];
    gBuffers[0].clear = 0;
    gBuffers[1].clear = 0;
    gBuffers[0].red = 0;
    gBuffers[0].green = 0;
    gBuffers[0].blue = 0;
    gBuffers[1].red = 0;
    gBuffers[1].green = 0;
    gBuffers[1].blue = 0;
}
