#include "types.h"

extern void initHudCompass(void);
extern void initHudLabels(void);
extern void initHudGauge(void);
extern void initHudPanel(void);
extern void initAimRing(void);
extern void initHudReticle(void);
extern void initHeadingTape(void);
extern void initHudGrid(void);
extern void initSpeedTape(void);
extern void initAltitudeTape(void);
extern void initAmmoDisplay(void);
extern void initRadar(void);
extern void initHudTargets(void);
extern void initTargetHud(void);
extern void initHudIndicators(void);
extern void initHudMarkers(void);
extern void initCuePanel(void);

extern int gSpeedTapeStep, gSpeedTapeScale, gSpeedTapeMinimum;
extern int gAltitudeTapeStep, gAltitudeTapeScale, gAltitudeTapeMinimum;
extern int gHudWarningState, gHudWarningDelay, gHudNumberDepth;
extern int gAimWarningFlags, gAimWarningCount, gAimWarningTimer;
extern int gHudMessageState, gAttackTimer, gHudAttackTime;
extern int gHudAttackState, gAimOffsetY, gAimOffsetX;
extern int gAimAlert;
extern int gTargetView;

void initFlightHud(void) {
    gSpeedTapeStep = 781255;
    gSpeedTapeScale = 7812550;
    gSpeedTapeMinimum = 39062750;
    gAltitudeTapeStep = 62420;
    gAltitudeTapeScale = 624200;
    gAltitudeTapeMinimum = 3121000;
    gHudWarningState = 0;
    gHudWarningDelay = 0;
    gHudNumberDepth = 1;
    gAimWarningFlags = 0;
    gAimWarningCount = 0;
    gAimWarningTimer = 0;
    gHudMessageState = 0;
    gAttackTimer = 3000;
    gHudAttackTime = 3000;
    gHudAttackState = 0;
    gAimOffsetY = 0;
    gAimOffsetX = 0;
    gAimAlert = 0;
    initHudCompass();
    initHudLabels();
    initHudGauge();
    initHudPanel();
    initAimRing();
    initHudReticle();
    initHeadingTape();
    initHudGrid();
    initSpeedTape();
    initAltitudeTape();
    initAmmoDisplay();
    initRadar();
    initHudTargets();
    initTargetHud();
    initHudIndicators();
    initHudMarkers();
    initCuePanel();
    gTargetView = 0;
}
