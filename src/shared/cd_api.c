#include "cd.h"

extern int cdInitDrive(void);
extern int cdWaitCommand(int mode, u8 *result);
extern int cdWaitData(int mode, u8 *result);
extern int gCdDebug;
extern char *gCdCommands[];
extern char *gCdInterrupts[];
extern char gCdUnknown[];
extern DiscCallback gCdSyncCallback;
extern DiscCallback gCdReadyCallback;
extern DiscCallback gCdDataCallback;

int CdResetDrive(void) {
    return cdInitDrive();
}

int CdSync(int mode, u8 *result) {
    return cdWaitCommand(mode, result);
}

int CdReady(int mode, u8 *result) {
    return cdWaitData(mode, result);
}

int CdSetDebug(int level) {
    int previous = gCdDebug;
    gCdDebug = level;
    return previous;
}

char *CdComstr(u8 command) {
    return command < 28 ? gCdCommands[command] : gCdUnknown;
}

char *CdIntstr(u8 interrupt) {
    return interrupt < 7 ? gCdInterrupts[interrupt] : gCdUnknown;
}

DiscCallback CdSyncCallback(DiscCallback callback) {
    DiscCallback previous = gCdSyncCallback;
    gCdSyncCallback = callback;
    return previous;
}

DiscCallback setDiscCallback(DiscCallback callback) {
    DiscCallback previous = gCdReadyCallback;
    gCdReadyCallback = callback;
    return previous;
}

DiscCallback CdDataCallback(DiscCallback callback) {
    DiscCallback previous = gCdDataCallback;
    gCdDataCallback = callback;
    return previous;
}
