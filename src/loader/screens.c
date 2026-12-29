#include "types.h"

typedef struct {
    u8 pad[0x148];
    unsigned flags;
} LoaderFlagState;

extern LoaderFlagState *gLoaderState;
int gCodeScreenStep, gLoaderFinishTimer, gLoaderCodeValue, gLoaderScreen;

typedef struct {
    s16 index, sequence[23];
} LoaderCombo;

extern LoaderCombo gLoaderCombos[];
extern u16 gLoaderPressed[];
extern int gLoaderComboDisplay, gLoaderCodeDisplay, gLoaderFlagDisplay, gLoaderDone;

void initCodeActors(void);
void updateLandingScreen(void);
int waitLoaderFiles(void);
void updateLoaderFlight(void);

void updateCodeScreen(void) {
    switch (gCodeScreenStep) {
    case 0:
        gLoaderCodeValue = 0;
        gCodeScreenStep = 1;
        gLoaderState->flags &= 0x7FFFFFFF;
        /* FAKE(asm): keep the flag store before the branch. */
        __asm__ volatile("" : : : "memory");
        break;
    case 1:
        gCodeScreenStep = 2;
        initCodeActors();
        break;
    case 2:
        gLoaderCodeDisplay = gLoaderCodeValue;
        gLoaderFlagDisplay = gLoaderState->flags;
        break;
    }
}

int checkLoaderCombo(int id) {
    int pad; /* FAKE(pad): retain the eight byte frame. */
    s16 index = gLoaderCombos[id].index;
    s16 key = gLoaderCombos[id].sequence[index];

    if (!key)
        return 1;
    if (gLoaderPressed[0]) {
        if ((s16)gLoaderPressed[0] == key)
            gLoaderCombos[id].index++;
        else
            gLoaderCombos[id].index = 0;
    }
    return 0;
}

void resetLoaderCombo(int id) {
    gLoaderCombos[id].index = 0;
}

void updateLoaderScreen(void) {
    if (waitLoaderFiles())
        gLoaderFinishTimer++;
    gLoaderComboDisplay = gLoaderCombos[0].index;
    switch (gLoaderScreen) {
    case 0:
        updateLandingScreen();
        break;
    case 1:
        updateCodeScreen();
        if (checkLoaderCombo(0)) {
            resetLoaderCombo(0);
            gLoaderState->flags |= 0x10000;
        }
        if (checkLoaderCombo(1)) {
            resetLoaderCombo(1);
            gLoaderState->flags |= 0x1;
        }
        if (checkLoaderCombo(2)) {
            resetLoaderCombo(2);
            gLoaderState->flags |= 0x200000;
        }
        if (checkLoaderCombo(3)) {
            resetLoaderCombo(3);
            gLoaderState->flags |= 0x400000;
        }
        if (checkLoaderCombo(4)) {
            resetLoaderCombo(3);
            gLoaderState->flags |= 0x80000000;
            /* FAKE(asm): keep the flag store before the branch. */
            __asm__ volatile("" : : : "memory");
        }
        break;
    case 2:
        updateLoaderFlight();
        break;
    }
    if (gLoaderFinishTimer >= 83)
        gLoaderDone = 1;
}
