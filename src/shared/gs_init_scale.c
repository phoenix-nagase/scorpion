#include "types.h"

extern unsigned gGsScreenWidth, gGsScreenHeight;
extern s16 gGsCenter[];
extern int gGsViewOffset, gGsFogEnabled, gGsViewScale;
void gsUpdateDrawOffset(void);

void gsInitViewScale(void) {
    gGsCenter[0] = gGsScreenWidth >> 1;
    gGsCenter[1] = gGsScreenHeight >> 1;
    gsUpdateDrawOffset();
    gGsViewOffset = 10;
    gGsFogEnabled = 0;
    gGsViewScale = 0x3FFF;
}
