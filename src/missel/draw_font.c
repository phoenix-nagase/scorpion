#include "../tittle/title_sprite.h"
#include "scene.h"

extern int gSelectionFrame, gSelectionPaused;
extern u16 gTitleGlyphCount;
extern TitleSprite gTitleGlyphs[];
extern void gsSortRotatedSprite(TitleSprite *, SelectionOT *, int);

void drawTitleGlyphs(void) {
    unsigned i;
    TitleSprite *p = gTitleGlyphs;
    for (i = 0; i < gTitleGlyphCount; i++, p++) {
        gsSortRotatedSprite(p, &gSelectionSmallTable[gSelectionFrame], 0);
    }
    if (!gSelectionPaused) gTitleGlyphCount = 0;
}
