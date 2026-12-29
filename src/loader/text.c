#include "loader.h"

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

void func_8002E580(u32 *, void *);

void flushLoaderText(void) {
    u32 i;
    LoaderGlyph *glyph = gLoaderText[gLoaderFrameIndex].glyphs;

    for (i = 0; i < gLoaderText[gLoaderFrameIndex].count; i++, glyph++) {
        func_8002E580(gLoaderActiveTables.last, glyph);
    }
    func_8002E580(gLoaderActiveTables.last, gLoaderDrawMode);
    gLoaderText[gLoaderFrameIndex].count = 0;
}
