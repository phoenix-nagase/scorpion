#include "types.h"

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y, w, h;
} FontTile;

typedef struct {
    u32 tag, color;
    s16 x, y;
    u8 u, v;
    u16 clut;
} FontGlyph;

typedef struct {
    FontTile tile;
    u32 mode[3];
    int capacity;
    FontGlyph *glyphs;
    u8 *text;
    int length;
} FontWindow;

extern FontWindow gDebugFontWindows[];
extern u32 gDebugFontTexture[];
extern u8 gDebugFontText[];
extern u16 gDebugFontClut, gDebugFontPage;
extern int gDebugFontCount, D_8008588C, gDebugFontUsed;
extern FontGlyph gDebugFontGlyphs[];

int LoadClut(u32 *, int, int);
int LoadTPage(u32 *, int, int, int, int, int, int);
void *debugFontMemset(void *, int, int);
void SetDrawMode(void *, int, int, int, void *);
void SetTile(void *);
void SetSprt8(void *);
void SetShadeTex(void *, int);

void loadDebugFont(int x, int y) {
    gDebugFontClut = LoadClut(gDebugFontTexture, x, y + 128);
    gDebugFontPage = LoadTPage(gDebugFontTexture + 128, 0, 0, x, y, 128, 32);
    gDebugFontCount = 0;
    debugFontMemset(gDebugFontWindows, 0, 176);
}

int openDebugFont(int x, int y, int w, int h, int background, int count) {
    FontGlyph *glyph;
    int i;

    if (gDebugFontCount >= 4)
        return -1;
    if (gDebugFontCount == 0)
        gDebugFontUsed = 0;
    if (count + gDebugFontUsed > 1024)
        count = 1024 - gDebugFontUsed;
    SetDrawMode(gDebugFontWindows[gDebugFontCount].mode, 0, 0, gDebugFontPage, 0);
    if (background) {
        FontWindow *array = gDebugFontWindows;

        SetTile(&array[gDebugFontCount].tile);
        array[gDebugFontCount].tile.r = 0;
        array[gDebugFontCount].tile.g = 0;
        array[gDebugFontCount].tile.b = 0;
    }
    {
        FontWindow *ptr = gDebugFontWindows;
        ptr = &ptr[gDebugFontCount];

        ptr->tile.x = x;
        ptr->tile.y = y;
        ptr->tile.w = w;
        ptr->tile.h = h;
    }
    gDebugFontWindows[gDebugFontCount].capacity = count;
    gDebugFontWindows[gDebugFontCount].length = 0;
    gDebugFontWindows[gDebugFontCount].text = gDebugFontText + gDebugFontUsed;
    gDebugFontWindows[gDebugFontCount].glyphs = gDebugFontGlyphs + gDebugFontUsed;
    *gDebugFontWindows[gDebugFontCount].text = 0;
    glyph = gDebugFontWindows[gDebugFontCount].glyphs;
    for (i = 0; i < count; i++) {
        SetSprt8(glyph);
        SetShadeTex(glyph, 1);
        glyph->clut = gDebugFontClut;
        glyph++;
    }
    gDebugFontUsed += count;
    return gDebugFontCount++;
}
