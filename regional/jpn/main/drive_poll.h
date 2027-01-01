#ifndef DRIVE_POLL_H
#define DRIVE_POLL_H

#include "drive.h"

int isHandlingInterrupt(void); /* PROTO: drive tests the full return register */
int cdServiceInterrupt(void);
extern volatile u8 gDriveSyncResult[8], gDriveReadyResult[8];
extern char gCdCommandError[], gCdDataError[];

extern int gCdDebug;
static inline void pollDrive(void) {
    if (isHandlingInterrupt())
        cdServiceInterrupt();
    if (gDriveSync == 5 && gCdDebug > 0)
        bootPrintf(gCdCommandError, gCdCommands[gDriveCommand], gDriveSyncResult[0]);
    if (gDriveReady == 5 && gCdDebug > 0)
        bootPrintf(gCdDataError, gDriveReadyResult[0]);
}

static inline void copyResult(u8 *dst, volatile u8 *src) {
    int i = 8;
    if (dst)
        while (i--)
            *dst++ = *src++;
}

#endif
