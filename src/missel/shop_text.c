#include "types.h"

int gShopModeLocal, gShopTextIndex, gShopTextRow, gShopTextLength, gShopTextLimit, gShopTextDelay, gShopTextFast, gShopTextPrevious;
u16 **gShopStage;
extern volatile u16 gScorePortPressed[], gSelectionPadHeld[];
extern unsigned gSelectionFrames;
extern u16 gShopTextTop[], gShopTextBottom[];
extern void drawMenuText(int, int, u16 *);
extern void initSelectionLabels(void);

int stepShopText(void) {
    int i;
    int pad[1]; /* FAKE(pad): retain text workspace */
    switch (gShopModeLocal) {
    case 0:
        *(volatile int *)&gShopTextIndex = 0; /* FAKE(expr): reset line index */
        *(volatile int *)&gShopTextIndex = 1; /* FAKE(expr): retain intermediate position */
        gShopTextIndex = 2;
        gShopTextLimit = (int)gShopStage[0];
        gShopModeLocal++;
        gShopTextRow = 0;
        gShopTextLength = 1;
        gShopTextFast = 0;
        gShopTextPrevious = -1;
        gShopTextTop[0] = 0;
        gShopTextBottom[0] = 0;
        break;
    case 1:
        drawMenuText(({ register int x __asm__("$4") = 32; x; }), 400, gShopTextTop); /* FAKE(asm): set x separately for each text line */
        drawMenuText(({ register int x __asm__("$4") = 32; x; }), 416, gShopTextBottom); /* FAKE(asm): set x separately for each text line */
        if (gSelectionPadHeld[0] & 0x20) { register int skip __asm__("$2") = 1; gShopTextFast = skip; } /* FAKE(asm): keep fast-forward value local */
        if (gShopTextRow >= 2) {
#ifdef REGION_EUR
            gShopTextDelay = 64;
#else
            gShopTextDelay = 88;
#endif
            gShopTextFast = 0;
            gShopModeLocal++;
            break;
        }
        if (!gShopTextRow) {
            for (i = 0; i < gShopTextLength; i++) gShopTextTop[i] = gShopStage[gShopTextIndex][i];
            gShopTextTop[i] = 0;
            gShopTextBottom[0] = 0;
        } else {
            for (i = 0; i < gShopTextLength; i++) gShopTextBottom[i] = gShopStage[gShopTextIndex + 1][i];
            gShopTextBottom[i] = 0;
        }
        if (!(gSelectionFrames & 3) || gShopTextFast) gShopTextLength++;
        if (gShopTextLength > 20 || gSelectionPadHeld[0] & 0x800) {
            gShopTextRow++;
            gShopTextLength = 0;
        }
        break;
    case 2:
        drawMenuText(({ register int x __asm__("$4") = 32; x; }), 400, gShopTextTop); /* FAKE(asm): set x separately for each text line */
        drawMenuText(({ register int x __asm__("$4") = 32; x; }), 416, gShopTextBottom); /* FAKE(asm): set x separately for each text line */
        if (--gShopTextDelay < 0 || gScorePortPressed[0] & 0x20 || gSelectionPadHeld[0] & 0x800) {
            gShopTextFast = 0;
            gShopTextIndex += 2;
            if (gShopTextIndex > gShopTextLimit || gSelectionPadHeld[0] & 0x800) gShopModeLocal++;
            else {
                gShopTextRow = 0;
                gShopTextLength = 1;
                gShopModeLocal--;
            }
        }
        break;
    case 3:
        initSelectionLabels();
        gShopModeLocal = 0;
        return 1;
    }
    return 0;
}
