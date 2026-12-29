#include "../tittle/title_sprite.h"

typedef struct { u16 count; TitleSprite glyphs[256]; } GlyphList;
extern GlyphList gTitleGlyphCount;

void initTitleGlyphs(void) {
    int i;
    TitleSprite *p;
    gTitleGlyphCount.count = 0;
    for (i = 0, p = gTitleGlyphCount.glyphs; i < 256; i++, p++) {
        p->attr = 0;
        p->r = p->g = p->b = 128;
        p->scaleX = p->scaleY = 4096;
        p->rotation = 0;
        p->mx = p->my = 0;
    }
}
