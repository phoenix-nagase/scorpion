#include "drive.h"

int isHandlingInterrupt(void); /* PROTO: drive tests the full return register */
int cdServiceInterrupt(void);
extern volatile u8 gDriveSyncResult[8], gDriveReadyResult[8];
extern char gCdCommandError[], gCdDataError[];

static inline void pollDrive(void) {
    if (isHandlingInterrupt())
        cdServiceInterrupt();
    if (gDriveSync == 5)
        bootPrintf(gCdCommandError, gCdCommands[gDriveCommand], gDriveSyncResult[0]);
    if (gDriveReady == 5)
        bootPrintf(gCdDataError, gDriveReadyResult[0]);
}

static inline void copyResult(u8 *dst, volatile u8 *src) {
    int i = 8;
    if (dst)
        while (i--)
            *dst++ = *src++;
}

int cdWaitCommand(int mode, u8 *result) {
    int status;

    startTimeout();
    do {
        if (timedOut())
            return -1;
        pollDrive();
        status = gDriveSync;
        if (status == 2 || status == 5) {
            gDriveSync = 2;
            __asm__(""); /* FAKE(asm): keep the result copy after the status store */
            copyResult(result, gDriveSyncResult);
            return status;
        }
    } while (!mode);
    return 0;
}

int cdWaitData(int mode, u8 *result) {
    int status;

    startTimeout();
    do {
        if (timedOut())
            return -1;
        pollDrive();
        status = gDriveReady;
        if (status) {
            gDriveReady = 0;
            __asm__(""); /* FAKE(asm): keep the result copy after the status store */
            copyResult(result, gDriveReadyResult);
            return status;
        }
    } while (!mode);
    return 0;
}
