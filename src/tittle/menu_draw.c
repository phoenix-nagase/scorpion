#include "gpu.h"

#include "rows.h"


extern unsigned char gMenuGlyphPixels[];
extern void expandMenuGlyph(unsigned char *, int);

int drawMenuRow(MenuList *list, MenuRow *row, int index) {
    int i = 0;
    int count;
    GpuRect rect;
    const unsigned char *line;
    row->index = index;
    if (index >= 0 && index < list->lineCount) {
        rect.x = row->x;
        rect.y = row->y;
        rect.w = 4;
        rect.h = 16;
        line = list->lines[index];
        while (line[i] != 0) {
            expandMenuGlyph(gMenuGlyphPixels, (line[i] << 8) | line[i + 1]);
            LoadImage(&rect, (u32 *)gMenuGlyphPixels);
            DrawSync(0);
            i += 2;
            rect.x += 4;
        }
    }
    if (!i) {
        row->active = 0;
        return 0;
    }
    count = i / 2;
    row->width = count * 16;
    row->active = 1;
    return count;
}

extern const unsigned short *getFontAddress(int code);

#define GLYPH_PAIR(bit) \
    dest[i++] = ((*src & (1 << (bit))) ? 1 : 0) | ((*src & (1 << ((bit) - 1))) ? 0x10 : 0)

void expandMenuGlyph(unsigned char *dest, int code) {
    const unsigned short *src = getFontAddress(code);
    int i = 0;
    while (i < 120) {
        GLYPH_PAIR(7);
        GLYPH_PAIR(5);
        GLYPH_PAIR(3);
        GLYPH_PAIR(1);
        GLYPH_PAIR(15);
        GLYPH_PAIR(13);
        GLYPH_PAIR(11);
        GLYPH_PAIR(9);
        src++;
    }
}

typedef struct {
    unsigned int flags;
    short x, y;
    unsigned short w, h;
    unsigned short tpage;
    unsigned char u, v;
    short clutX, clutY;
    unsigned char r, g, b;
    short pivotX, pivotY;
    short scaleX, scaleY;
    int rotation;
} MenuSprite;


void initMenuSprite(MenuSprite *sprite) {
    unsigned short tpage = GetTPage(0, 0, 320, 0);
    sprite->flags = 0;
    sprite->w = 8;
    sprite->h = 8;
    sprite->tpage = tpage;
    sprite->u = 0;
    sprite->v = 0;
    sprite->x = 160;
    sprite->y = 120;
    sprite->clutX = 0;
    sprite->clutY = 480;
    sprite->r = 128;
    sprite->g = 128;
    sprite->b = 128;
    sprite->pivotX = 4;
    sprite->pivotY = 4;
    sprite->scaleX = 4096;
    sprite->scaleY = 4096;
    sprite->rotation = 0;
}
