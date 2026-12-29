#include "../tittle/title_sprite.h"

typedef struct { u16 count; TitleSprite glyphs[1024]; } CharacterList;
extern CharacterList gTitleCharacters;

void initSelectionCharacters(void) {
    int i;
    TitleSprite *p;
    u16 page = GetTPage(0, 1, 512, 256);
    gTitleCharacters.count = 0;
    for (i = 0, p = gTitleCharacters.glyphs; i < 1024; i++, p++) {
        p->attr = 0x08000000;
        p->x = p->y = 0;
        p->w = p->h = 16;
        p->tpage = page;
        p->u = p->v = 0;
        p->cx = 320;
        p->cy = 511;
        p->r = p->g = p->b = 128;
        p->mx = p->my = 8;
        p->scaleX = p->scaleY = 4096;
        p->rotation = 0;
    }
}
