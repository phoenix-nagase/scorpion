#include "cd.h"

extern char gDriveInitFormat[];
extern volatile u16 *gDriveSpu;
extern int gDriveSync, gDriveReady;
extern DiscCallback gCdSyncCallback, gCdReadyCallback;
void ResetCallback(void);
DmaCallback InterruptCallback(int, DmaCallback);
void dispatchDriveEvents(void);
int bootPrintf(const char *, ...);
int cdSendCommand(u8, u8 *, u8 *, int);
extern volatile u8 *gDriveIndex, *gDrivePort1, *gDrivePort2, *gDrivePort3;
int cdWaitCommand(int, u8 *);

static inline int cdSetMix(u8 *mix) {
    cdWaitCommand(0, 0);
    *gDriveIndex = 2;
    *gDrivePort2 = mix[0];
    *gDrivePort3 = mix[1];
    *gDriveIndex = 3;
    *gDrivePort1 = mix[2];
    *gDrivePort2 = mix[3];
    *gDrivePort3 = 0x20;
    return 0;
}

int cdInitDrive(void) {
    u8 mix[4];
    u8 scratch[8]; /* FAKE(pad): retain the original stack frame */
    extern u8 gDriveCommand, gDriveSyncResult[], gDriveReadyResult[];
    extern u32 gCdRequest[];

    bootPrintf(gDriveInitFormat, &gDriveCommand, &gDriveSync, &gDriveReady,
               gDriveSyncResult, gDriveReadyResult, gCdRequest);
    gDriveSync = 2;
    gDriveReady = 0;
    gCdReadyCallback = 0;
    gCdSyncCallback = 0;
    ResetCallback();
    InterruptCallback(2, dispatchDriveEvents);
    if (!gDriveSpu[0xDC] && !gDriveSpu[0xDD]) {
        gDriveSpu[0xC0] = 0x3FFF;
        gDriveSpu[0xC1] = 0x3FFF;
    }
    gDriveSpu[0xD8] = 0x3FFF;
    gDriveSpu[0xD9] = 0x3FFF;
    gDriveSpu[0xD5] = 0xC001;
    mix[0] = mix[2] = 128;
    mix[1] = mix[3] = 0;
    cdSetMix(mix);
    if (cdSendCommand(1, 0, 0, 0) || cdSendCommand(10, 0, 0, 0))
        return -1;
    return cdWaitCommand(0, 0) == 2 ? 0 : -1;
}
