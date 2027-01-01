#include "types.h"

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b, pad;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} HudSprite;

extern void GsSortSprite(HudSprite *, void *, int);
extern void *gAimTable;
extern int gCueState, gCaptionsDisabled, gTargetView;
extern HudSprite gCuePanel;
extern char gCueBackdrop[];
extern void gsSortBox(void *, void *, int);

void drawCuePanel(void) {
    /* FAKE(asm): preserve the original register allocation */
    register void *table __asm__("$5");
    if (gCueState) {
        table = gAimTable;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        GsSortSprite(&gCuePanel, table, 1);
    }
    if ((!gTargetView || gCueState) && !gCaptionsDisabled) {
        table = gAimTable;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        gsSortBox(gCueBackdrop, table, 1);
    }
}
