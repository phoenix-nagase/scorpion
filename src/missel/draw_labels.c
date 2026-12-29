#include "../tittle/title_sprite.h"
#include "scene.h"

extern int gSelectionFrame, gSelectionPaused;
u32 *gSelectionLabelBuffer;
extern u32 gSelectionLabelPixels[];
extern TitleSprite gSelectionLabelSprites[];
typedef struct { u16 count; TitleSprite glyphs[40]; } SelectionLabels;
extern SelectionLabels gSelectionLabels;
extern void func_80047E18(TitleSprite *, SelectionOT *, int);

void drawSelectionLabels(void) {
    unsigned i;
    TitleSprite *p = gSelectionLabelSprites;
    gSelectionLabelBuffer = gSelectionLabelPixels;
    for (i = 0; i < gSelectionLabels.count; i++, p++) {
        func_80047E18(p, &gSelectionSmallTable[gSelectionFrame], 0);
    }
    if (!gSelectionPaused) gSelectionLabels.count = 0;
}
