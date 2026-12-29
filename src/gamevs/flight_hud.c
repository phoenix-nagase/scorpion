#include "types.h"

typedef struct { u8 pad[0x1C]; int hit; } HudFlight;
extern HudFlight *gFlightObjects[];
extern int gTargetView, gAimOffsetX, gAimOffsetY, gAimAlert;
extern int biosRand(void), drawHudWarnings(int);
extern void findNearestThreat(int);
extern void drawHudMarker(int);
extern void drawHealthPanel(int);
extern void drawReticleLines(int); /* PROTO: the caller passes a player slot ignored by this function */
extern void drawAimRing(int); /* PROTO: the caller passes a player slot ignored by this function */
extern void drawPitchLadder(int);
extern void drawSpeedDisplay(int);
extern void drawAltitudeDisplay(int);
extern void drawThreatDisplay(int);
extern void drawTargetDisplay(int);
extern void drawHudTarget(int);

void drawFlightHud(int slot) {
    /* FAKE(asm): preserve the original register allocation */
    register int range __asm__("$16");
    register int divisor __asm__("$17");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int player __asm__("$18") = slot;

    findNearestThreat(slot);
    switch (gTargetView) {
    case 0:
        if (gAimOffsetX || gAimOffsetY || !gFlightObjects[player]->hit) {
            gAimOffsetY = 0;
            gAimOffsetX = 0;
            gAimAlert = 0;
        } else {
            value = player << 2;
            __asm__("" : "=r"(value) : "0"(value) : "memory"); /* FAKE(asm): reload object fields */
            value = *(int *)((char *)gFlightObjects + value);
            if (((HudFlight *)value)->hit == 2) {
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
                temp -= 1;
            }
            gAimOffsetY = temp;
            gAimAlert = 1;
        }
        temp = drawHudWarnings(player);
        if (temp == 1) gAimAlert = temp;
        drawHudMarker(player);
        drawHealthPanel(player);
        drawReticleLines(player);
        drawAimRing(player);
        drawPitchLadder(player);
        drawSpeedDisplay(player);
        drawAltitudeDisplay(player);
        drawThreatDisplay(player);
        drawTargetDisplay(player);
        drawHudTarget(player);
        break;
    case 1:
        break;
    case 2:
        break;
    }
    value = player << 2;
    value = *(int *)((char *)gFlightObjects + value);
    ((HudFlight *)value)->hit = 0;
}
