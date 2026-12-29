#include "drive_poll.h"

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
