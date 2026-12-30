#include "types.h"

extern int gHudTimerPair[], gHudWarningPair[], gHudStatePair[], gHudFramePair[];
extern int gHudWarningState, gHudWarningDelay, gHudMessageState, gAttackTimer, gHudAttackTime;
extern int gAimOffsetY, gAimOffsetX, gAimAlert, gTargetView;
extern int *gFlightObjects[], *gSecondFlightObject;
extern void initHudLabels(void), initHudPanel(void), initAimRing(void), initHudReticle(void);
extern void initHudGrid(void), initRadar(void), initHudTargets(void);
extern int initSpeedDisplay(void), initAltitudeDisplay(void);
extern void initTargetHud(void), initHudCursor(void), initHudMarker(void);

void initFlightHud(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int *pair __asm__("$2");
    register int *other __asm__("$3");
    register int *first __asm__("$4");
    register int value __asm__("$2");

    pair = gHudTimerPair;
    __asm__("" : "=r"(pair) : "0"(pair)); /* FAKE(asm): preserve load and argument order */
    pair[1] = 0;
    pair[0] = 0;
    pair = gHudWarningPair;
    __asm__("" : "=r"(pair) : "0"(pair)); /* FAKE(asm): preserve load and argument order */
    pair[1] = 0;
    pair[0] = 0;
    first = gFlightObjects[0];
    other = gSecondFlightObject;
    value = -1;
    gHudWarningState = 0;
    gHudWarningDelay = 0;
    gHudMessageState = 0;
    gAimOffsetY = 0;
    gAimOffsetX = 0;
    gAimAlert = 0;
    other[5] = value;
    first[5] = value;
    pair = gHudStatePair;
    __asm__("" : "=r"(pair) : "0"(pair)); /* FAKE(asm): preserve load and argument order */
    pair[1] = 0;
    pair[0] = 0;
    pair = gHudFramePair;
    __asm__("" : "=r"(pair) : "0"(pair)); /* FAKE(asm): preserve load and argument order */
    pair[1] = 0;
    pair[0] = 0;
    gAttackTimer = 3000;
    gHudAttackTime = 3000;
    initHudLabels();
    initHudPanel();
    initAimRing();
    initHudReticle();
    initHudGrid();
    initSpeedDisplay();
    initAltitudeDisplay();
    initRadar();
    initHudTargets();
    initTargetHud();
    initHudCursor();
    initHudMarker();
    gTargetView = 0;
}
