#include "types.h"

typedef struct {
    u8 pad0[0x120];
    int mode, unused, variant;
    u8 pad1[0x20];
    int option;
    u8 pad2[0x58];
    int stage;
    u8 pad3[0x14];
    int nextProgram;
} LoaderStageState;

extern LoaderStageState *gLoaderState;
int gLoaderFilesChosen;
extern int gLoaderBusy;
void queueLoaderFiles(int, int, int, int, int);

void chooseLoaderFiles(void) {
    switch (gLoaderState->nextProgram) {
    case 5:
        queueLoaderFiles(1, 0, 0, 0, 0);
        break;
    case 2:
        /* FAKE(asm): keep the first argument out of the switch delay slot. */
        __asm__ volatile("" : : : "$4");
        queueLoaderFiles(2, gLoaderState->mode, gLoaderState->variant,
                      gLoaderState->stage - 1, gLoaderState->option);
        break;
    case 3:
        queueLoaderFiles(3, 1, 1, 0, 0);
        break;
    }
}

int waitLoaderFiles(void) {
    if (!gLoaderFilesChosen) {
        gLoaderFilesChosen = 1;
        chooseLoaderFiles();
        gLoaderBusy = 1;
    } else if (!gLoaderBusy) {
        return 1;
    }
    return 0;
}
