#include "gpu.h"

extern void expandMenuGlyph(u8 *, int);
extern u32 gTitlePalette[], gTitlePaletteA[], gTitlePaletteB[];
extern u8 gTitleCharBuffer[2048];
extern const u8 *gTitleCharLines[], *gTitleCharRows[];
extern u8 gTitleCharBitmap[][16][120];

void uploadTitlePalette(void) {
    GpuRect rect;
    rect.x = 0;
    rect.y = 484;
    rect.w = 1;
    rect.h = 1;
    LoadImage(&rect, gTitlePalette);
}

void uploadTitleCharacters(void) {
    int i, j;
    const u8 *line;
    GpuRect rect;
    rect.x = 768;
    rect.y = 256;
    rect.w = 64;
    rect.h = 16;
    for (i = 0; i < 2048; i++) gTitleCharBuffer[i] = 0;
    for (i = 0; i < 16; i++, rect.y += 16) {
        LoadImage(&rect, (u32 *)gTitleCharBuffer);
        DrawSync(0);
    }
    rect.y = 256;
    rect.w = 4;
    for (i = 0; i < 9; i++, rect.y += 16) {
        line = gTitleCharLines[i];
        for (j = 0; line[j]; j += 2, rect.x += 4) {
            expandMenuGlyph(gTitleCharBuffer, (line[j] << 8) | line[j + 1]);
            LoadImage(&rect, (u32 *)gTitleCharBuffer);
            DrawSync(0);
        }
        rect.x = 768;
    }
    rect.x = 0;
    rect.y = 484;
    rect.w = 2;
    rect.h = 1;
    LoadImage(&rect, gTitlePaletteA);
    rect.x = 16;
    rect.y = 484;
    rect.w = 2;
    rect.h = 1;
    LoadImage(&rect, gTitlePaletteB);
}

void expandTitleCharacters(void) {
    int i, j;
    const u8 *line;
    for (i = 0; i < 12; i++) {
        __asm__(""); /* FAKE(asm): leave the outer branch delay slot empty */
        line = gTitleCharRows[i];
        for (j = 0; j < 32; j += 2) {
            expandMenuGlyph(gTitleCharBitmap[i][j / 2], (line[j] << 8) | line[j + 1]);
        }
    }
}
