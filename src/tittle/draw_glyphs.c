#include "title_sprite.h"
#include "scene.h"

extern int gTitleBuffer;
extern SelectionOT gTitleOT[];
typedef struct { u16 count; TitleSprite glyphs[1024]; } CharacterList;
extern CharacterList gTitleGlyphCount;
extern void gsSortRotatedSprite(TitleSprite *, SelectionOT *, int);

void drawTitleGlyphs(void) {
    TitleSprite *sprite;
    unsigned i;
    for (i = 0, sprite = gTitleGlyphCount.glyphs; i < gTitleGlyphCount.count; i++, sprite++) {
        gsSortRotatedSprite(sprite, &gTitleOT[gTitleBuffer], 0);
    }
    gTitleGlyphCount.count = 0;
}
