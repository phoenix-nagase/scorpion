#include "loader.h"
#include "gpu.h"

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
} LoaderGlyph;

typedef struct {
    u16 count;
    LoaderGlyph glyphs[1024];
} LoaderText;

extern LoaderText gLoaderText[2];
extern u32 gLoaderDrawMode[3];

void SetSprt8(void *);
void SetSemiTrans(void *, int);
void SetShadeTex(void *, int);
void SetDrawMode(u32 *, int, int, u16, GpuRect *);

void initLoaderText(void) {
    int i, j;
    LoaderGlyph *glyph;
    u16 clut = GetClut(0, 63);

    for (i = 0; i < 2; i++) {
        gLoaderText[i].count = 0;
        for (j = 0, glyph = gLoaderText[i].glyphs; j < 1024; j++, glyph++) {
            SetSprt8(glyph);
            SetSemiTrans(glyph, 0);
            SetShadeTex(glyph, 1);
            glyph->u = 0;
            glyph->v = 0;
            glyph->x = 0;
            glyph->y = 0;
            glyph->clut = clut;
        }
    }
    SetDrawMode(gLoaderDrawMode, 0, 0, GetTPage(0, 0, 0, 0), 0);
}

s16 addLoaderText(u16 x, u16 y, u8 *text) {
    u16 index = gLoaderText[gLoaderFrameIndex].count;
    u16 count = 0;
    u8 c;

    while ((c = *text++)) {
        c -= 32;
        gLoaderText[gLoaderFrameIndex].glyphs[index].u = c * 8 % 256;
        /* FAKE(asm): preserve the character between the two texture coordinates. */
        __asm__("" : "=r"(c) : "0"(c));
        gLoaderText[gLoaderFrameIndex].glyphs[index].v = (c >> 2) & 56;
        gLoaderText[gLoaderFrameIndex].glyphs[index].x = x;
        gLoaderText[gLoaderFrameIndex].glyphs[index].y = y;
        index++;
        count++;
        x += 8;
        if (index >= 1024)
            return -1;
    }
    gLoaderText[gLoaderFrameIndex].count = index;
    return count * 8;
}
