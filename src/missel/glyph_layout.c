#include "../tittle/title_sprite.h"

typedef struct { u16 count; TitleSprite glyphs[40]; } SelectionLabels;
extern SelectionLabels gSelectionLabels;
extern short uploadLabelGlyphs(short, short, u16 *, u8, u16);

void placeLabelGlyphs(short x, short y, u16 *str, u8 color, u8 vertical) {
    u16 start = gSelectionLabels.count;
    u16 count, i;
    count = uploadLabelGlyphs(960 | (gSelectionLabels.glyphs[start].u >> 2), gSelectionLabels.glyphs[start].v, str, color, start);
    if (vertical == 1) {
        for (i = 0; i < count; i++) {
            gSelectionLabels.glyphs[start + i].y = (y + i * 32) - 240;
            gSelectionLabels.glyphs[start + i].x = x - 320;
        }
    } else {
        for (i = 0; i < count; i++) {
            gSelectionLabels.glyphs[start + i].x = (x + i * 32) - 320;
            gSelectionLabels.glyphs[start + i].y = y - 240;
        }
    }
    gSelectionLabels.count = start + count;
}
