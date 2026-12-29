#include "types.h"

typedef struct { u8 pad[0x1C]; int hit; } HudFlight;
extern HudFlight *gFlightObjects[];
extern int gTargetView, gAimOffsetX, gAimOffsetY, gAimAlert;
extern int biosRand(void), drawHudWarnings(void);
extern void findNearestThreat(void), updateFlightSound(int);
extern void updateAimWarning(void);
extern void updateThreatWarning(void);
extern void drawCuePanel(void);
extern void drawHudMarker(void);
extern void drawTargetPanel(void);
extern void drawHealthPanel(void);
extern void drawHudGauge(void);
extern void drawReticleLines(void);
extern void drawAimRing(void);
extern void drawHeadingTape(void);
extern void drawPitchLadder(void);
extern void drawSpeedTape(void);
extern void drawAltitudeTape(void);
extern void drawAmmoDisplay(void);
extern void drawThreatDisplay(void);
extern void drawTargetDisplay(void);
extern void drawHudTarget(void);

void drawFlightHud(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int range __asm__("$16");
    register int divisor __asm__("$17");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int cue __asm__("$4");

    findNearestThreat();
    switch (gTargetView) {
    case 0:
        if (gAimOffsetX || gAimOffsetY || !gFlightObjects[0]->hit) {
            gAimOffsetY = 0;
            gAimOffsetX = 0;
            gAimAlert = 0;
        } else {
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            if (gFlightObjects[0]->hit == 2) {
                divisor = 992;
                value = biosRand();
                __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
                value /= divisor;
                range = 33;
                __asm__("" : "=r"(range) : "0"(range)); /* FAKE(asm): preserve load and argument order */
                temp = value % range;
                temp -= 16;
                gAimOffsetX = temp;
                value = biosRand();
                value /= divisor;
                temp = value % range;
                cue = 8;
                temp -= 16;
            } else {
                divisor = 10922;
                value = biosRand();
                __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
                value /= divisor;
                range = 3;
                __asm__("" : "=r"(range) : "0"(range)); /* FAKE(asm): preserve load and argument order */
                temp = value % range;
                temp -= 1;
                gAimOffsetX = temp;
                value = biosRand();
                value /= divisor;
                temp = value % range;
                cue = 9;
                temp -= 1;
            }
            gAimOffsetY = temp;
            updateFlightSound(cue);
            gAimAlert = 1;
        }
        temp = drawHudWarnings();
        if (temp == 1) gAimAlert = temp;
        updateAimWarning();
        updateThreatWarning();
        drawCuePanel();
        drawHudMarker();
        drawTargetPanel();
        drawHealthPanel();
        drawHudGauge();
        drawReticleLines();
        drawAimRing();
        drawHeadingTape();
        drawPitchLadder();
        drawSpeedTape();
        drawAltitudeTape();
        drawAmmoDisplay();
        drawThreatDisplay();
        drawTargetDisplay();
        drawHudTarget();
        break;
    case 1:
        updateAimWarning();
        updateThreatWarning();
        drawCuePanel();
        drawHudMarker();
        drawTargetPanel();
        drawHudWarnings();
        drawHealthPanel();
        drawAmmoDisplay();
        drawTargetDisplay();
        break;
    case 2:
        drawCuePanel();
        break;
    }
}
