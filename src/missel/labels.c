#include "../tittle/title_sprite.h"

typedef struct { u16 count; TitleSprite glyphs[40]; } SelectionLabels;
extern SelectionLabels gSelectionLabels;
u32 *gSelectionLabelBuffer;
extern u32 gSelectionLabelPixels[];
extern u16 gSelectionLabelCodes[];

void initSelectionLabels(void) {
    int i;
    TitleSprite *p;
    u16 page;
    gSelectionLabelBuffer = gSelectionLabelPixels;
    for (i = 39; i >= 0; i--) gSelectionLabelCodes[i] = 0;
    for (i = 1279; i >= 0; i--) gSelectionLabelPixels[i] = 0;
    page = GetTPage(0, 1, 960, 0);
    gSelectionLabels.count = 0;
    for (i = 0, p = gSelectionLabels.glyphs; i < 40; i++, p++) {
        p->x = p->y = 0;
        p->w = 16;
        p->h = 16;
        p->tpage = page;
        p->u = i * 16 % 256;
        p->v = (i / 16) * 16;
        p->cx = 320;
        p->cy = 511;
        p->r = p->g = p->b = 128;
        p->mx = p->my = 0;
        p->scaleX = 8192;
        p->scaleY = 8192;
        p->rotation = 0;
    }
}
