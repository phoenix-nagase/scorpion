#ifndef DRIVE_H
#define DRIVE_H

#include "cd.h"

int VSync(int);
int bootPrintf(const char *, ...);
int cdInitDrive(void);
extern char *gCdCommands[], *gCdInterrupts[];
extern char gCdTimeoutFormat[];
extern int gDriveDeadline, gDrivePolls;
extern u8 gDriveCommand;
extern int gDriveSync, gDriveReady;

static inline void startTimeout(void) {
    gDriveDeadline = VSync(-1) + 480;
    gDrivePolls = 0;
}

static inline int timedOut(void) {
    if (VSync(-1) > gDriveDeadline || gDrivePolls++ > 0xF00000) {
        bootPrintf(gCdTimeoutFormat, gCdCommands[gDriveCommand], gCdInterrupts[gDriveSync], gCdInterrupts[gDriveReady]);
        cdInitDrive();
        return -1;
    }
    return 0;
}

#endif
