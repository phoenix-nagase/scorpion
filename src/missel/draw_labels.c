#include "../tittle/title_sprite.h"
#include "scene.h"

extern int gSelectionFrame, gSelectionPaused;
u32 *gSelectionLabelBuffer;
extern u32 gSelectionLabelPixels[];
extern TitleSprite gSelectionLabelSprites[];
typedef struct { u16 count; TitleSprite glyphs[40]; } SelectionLabels;
extern SelectionLabels gSelectionLabels;
extern void gsSortRotatedSprite(TitleSprite *, SelectionOT *, int);

void drawSelectionLabels(void) {
    unsigned i;
    TitleSprite *p = gSelectionLabelSprites;
    gSelectionLabelBuffer = gSelectionLabelPixels;
    for (i = 0; i < gSelectionLabels.count; i++, p++) {
        gsSortRotatedSprite(p, &gSelectionSmallTable[gSelectionFrame], 0);
    }
    if (!gSelectionPaused) gSelectionLabels.count = 0;
}
