#define DRIVE_STATUS volatile
#include "drive.h"

extern volatile u8 *gDriveIndex, *gDrivePort1, *gDrivePort2, *gDrivePort3;
extern volatile u8 gDriveSyncResult[], gDriveReadyResult[];
extern volatile int gCdStatus;
extern int gDiscId, gReturnsStatus[], gExpectsCompletion[];
extern char gUnhandledCdInterrupt[];

/* FAKE(expr): preserve the byte stores to the shared response buffers. */
static inline void saveResponse(volatile u8 *dst, u8 *src) {
    int i = 8;
    if (dst)
        while (i--)
            *dst++ = *src++;
}

int cdServiceInterrupt(void) {
    int error;
    int status, i;
    u8 result[8];

    *gDriveIndex = 1;
    status = *gDrivePort3 & 7;
    if (!status)
        return 0;
    for (i = 0; i < 8; i++) {
        if (!(*gDriveIndex & 32))
            break;
        result[i] = *gDrivePort1;
    }
    for (; i < 8; i++)
        result[i] = 0;
    *gDriveIndex = 1;
    *gDrivePort3 = 7;
    *gDrivePort2 = 7;
    if (gReturnsStatus[gDriveCommand]) {
        if (!(gCdStatus & 16) && (result[0] & 16))
            gDiscId++;
        gCdStatus = result[0];
    }
    error = gCdStatus & 28;
    switch (status) {
    case 3:
        if (error) {
            gDriveSync = 5;
            saveResponse(gDriveSyncResult, result);
            return 2;
        }
        if (!gDriveSync && gExpectsCompletion[gDriveCommand]) {
            gDriveSync = 3;
            saveResponse(gDriveSyncResult, result);
            return 1;
        }
        gDriveSync = 2;
        saveResponse(gDriveSyncResult, result);
        return 2;
    case 2:
        gDriveSync = error ? 5 : 2;
        saveResponse(gDriveSyncResult, result);
        return 2;
    case 1:
        gDriveReady = error ? 5 : 1;
        saveResponse(gDriveReadyResult, result);
        return 4;
    case 4:
        gDriveReady = error ? 5 : 4;
        saveResponse(gDriveReadyResult, result);
        return 4;
    case 5:
        gDriveSync = gDriveReady = 5;
        saveResponse(gDriveSyncResult, result);
        saveResponse(gDriveReadyResult, result);
        return 6;
    default:
        bootPrintf(gUnhandledCdInterrupt, status);
        return -1;
    }
}
