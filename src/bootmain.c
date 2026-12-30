#include "common.h"
#include "functions.h"
#include "boot.h"

BootState *gBootState = (BootState *)0x80010000;

int main(void) {
    /* Retail passes the two stack slots to Exec without initializing them. */
    int argc;
    char **argv;
    int i;
    int *p;

    ResetCallback();
    CdInit();
    for (i = 0, p = (int *)gBootState; i < 0x800U; i++, p++) {
        *p = 0;
    }
    gBootState->program = 1;
    gBootState->movieSelector = (s16)0x8102;
    buildFileIndex(gBootFiles, 0x142);
    for (i = 0; i < 7; i++) {
        gRequestIds[i] = i;
    }
    gRequestCount = 7;
    readProgramHeaders(gPrograms);
    for (i = 0; i < 7; i++) {
        gPrograms[i].stack = gProgramStack;
        gPrograms[i].stackSize = 0;
    }
    i = 0; /* FAKE(dead): retail clears the loop counter once more */
    for (;;) {
        gRequestIds[0] = gBootState->program;
        gRequestCount = 1;
        resetFrameCount();
        while (gRequestCount) {
            updateDiscQueue();
            waitFrame();
        }
        bootPreExecHook();
        StopCallback();
        EnterCriticalSection();
        Exec(&gPrograms[gBootState->program], argc, argv);
        ResetCallback();
        CdInit();
    }
    StopCallback(); /* FAKE(dead): unreachable cleanup in the original */
}
