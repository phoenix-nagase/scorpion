#include "sprite.h"

extern int gLoaderFrameCount;
extern int gLoaderExiting;

typedef struct {
    int program;
    int reserved[6];
    int option;
    int pad[62];
    int field118, field11C, mode;
    int pad2[5];
    int field138, field13C;
    int pad3[2];
    int flags;
} LoaderFlightState;

extern LoaderFlightState *gLoaderState;
extern int gFlightStep, gLoaderScore, gPlayerFlying, gTargetActive;
extern int gFlightPreviousScore, gFlightTimer, gLoaderDirection, gLoaderSpeed;
extern int gLoaderBusy;
extern s16 gPlayerX, gPlayerY, gTargetX, gTargetY;
extern s16 gFlightSpinnerTask;
extern LoaderSprite gFlightSpinnerSprites[];
extern u8 gLoaderColor[3];
extern u8 gFlightTimeLabel[], gFlightScoreLabel[], gFlightRateLabel[], gFlightLoadingLabel[];
extern u8 gFlightFinalLabel[], gFlightFinalUnits[], gFlightBonusLabel[];

void biosSeedRandom(int);
int biosRandom(void);
void initFlightSprites(void);
s16 addLoaderText(u16, u16, u8 *);
s16 addLoaderNumber(u16, u16, int, u16, u16);

/* Preserve the signed task index in the call. */
#define attachTask ((int (*)(int, LoaderActor *, int))attachLoaderActor)

#ifdef REGION_EUR
#define FLIGHT_SECONDS (gFlightTimer / 50)
#define FLIGHT_BONUS_RATE 400
#define FLIGHT_CENTISECONDS (gFlightTimer % 50 * 2)
#else
#define FLIGHT_SECONDS (gFlightTimer / 60)
#define FLIGHT_BONUS_RATE 460
#define FLIGHT_CENTISECONDS (gFlightTimer % 60 * 10 / 6)
#endif

void updateLoaderFlight(void) {
    int i;
    int rate;
    u8 *color;

    switch (gFlightStep) {
    case 0:
        gFlightStep = 1;
        biosSeedRandom(gLoaderState->program + gLoaderState->option +
                      gLoaderState->field118 + gLoaderState->field11C +
                      gLoaderState->mode + gLoaderState->field138 + gLoaderState->field13C);
        gLoaderScore = 0;
        gLoaderDirection = biosRandom() % 4;
        gLoaderSpeed = gLoaderState->field11C % 3;
        gPlayerFlying = 0;
        gPlayerX = 0;
        gPlayerY = 0;
        gTargetActive = 0;
        gTargetX = 0;
        gTargetY = 0;
        gFlightPreviousScore = 0;
        gFlightTimer = 0;
        gLoaderExiting = 0;
        break;
    case 1:
        gFlightStep = 2;
        /* FAKE(expr): the caller passes an unused zero to the initializer. */
        ((void (*)(int))initFlightSprites)(0);
        break;
    case 2:
        gFlightTimer++;
        if (gLoaderScore != gFlightPreviousScore) {
            gLoaderColor[0] = 205;
            gLoaderColor[1] = 205;
            gLoaderColor[2] = 205;
        } else {
            gLoaderColor[0] = 10;
            gLoaderColor[1] = 10;
            gLoaderColor[2] = 10;
        }
        gFlightPreviousScore = gLoaderScore;
        addLoaderText(16, 8, gFlightTimeLabel);
        addLoaderNumber(64, 8, FLIGHT_SECONDS, 2, 0);
        addLoaderNumber(88, 8, FLIGHT_CENTISECONDS, 2, 1);
        addLoaderText(16, 16, gFlightScoreLabel);
        addLoaderNumber(64, 16, gLoaderScore, 5, 0);
        addLoaderText(16, 24, gFlightRateLabel);
        rate = gLoaderScore * 10000 / (FLIGHT_SECONDS * 100 + FLIGHT_CENTISECONDS + 1);
        addLoaderNumber(64, 24, rate / 100, 2, 0);
        addLoaderNumber(88, 24, rate % 100, 2, 1);
        if ((unsigned)gLoaderFrameCount % 60 < 30)
            addLoaderText(112, 184, gFlightLoadingLabel);
        if (!gLoaderBusy) {
            gLoaderExiting = 1;
            gLoaderColor[0] = 60;
            gLoaderColor[1] = 120;
            gLoaderColor[2] = 120;
            for (i = 0; i < 8; i++) {
                attachTask(gFlightSpinnerTask, &gFlightSpinnerSprites[i].actor, 0);
                gFlightSpinnerSprites[i].index = i;
            }
            gFlightStep++;
        }
        break;
    case 3:
        gLoaderExiting = 2;
        addLoaderText(16, 24, gFlightFinalLabel);
        addLoaderText(16, 32, gFlightFinalUnits);
        rate = gLoaderScore * 10000 / (FLIGHT_SECONDS * 100 + FLIGHT_CENTISECONDS + 1);
        addLoaderNumber(64, 24, rate / 100, 2, 0);
        addLoaderNumber(88, 24, rate % 100, 2, 1);
        if (rate >= FLIGHT_BONUS_RATE) {
            addLoaderText(98, 104, gFlightBonusLabel);
            gLoaderState->flags |= 0x100000;
        }
        color = gLoaderColor;
        /* FAKE(asm): the fade loop keeps a base pointer. */
        __asm__("" : "=r"(color) : "0"(color));
        for (i = 0; i < 2; i++) {
            if (color[0]) {
                /* FAKE(asm): retain distinct test and decrement loads. */
                __asm__ volatile("" : : : "memory");
                color[0]--;
            }
            if (color[1]) {
                /* FAKE(asm): retain distinct test and decrement loads. */
                __asm__ volatile("" : : : "memory");
                color[1]--;
            }
            if (color[2]) {
                /* FAKE(asm): retain distinct test and decrement loads. */
                __asm__ volatile("" : : : "memory");
                color[2]--;
            }
        }
        break;
    }
}
