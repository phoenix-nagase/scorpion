#include "cd.h"

extern volatile u8 *gDriveIndex;
extern int gDriveReady, gDriveSync;
extern u8 gDriveReadyResult[], gDriveSyncResult[];
/* PROTO: interrupt dispatch passes full-width status codes. */
extern void (*gCdReadyCallback)(int, u8 *), (*gCdSyncCallback)(int, u8 *);
int cdServiceInterrupt(void);

void dispatchDriveEvents(void) {
    int index = *gDriveIndex & 3;
    int flags;
    while ((flags = cdServiceInterrupt())) {
        if ((flags & 4) && gCdReadyCallback)
            gCdReadyCallback(gDriveReady, gDriveReadyResult);
        if ((flags & 2) && gCdSyncCallback)
            gCdSyncCallback(gDriveSync, gDriveSyncResult);
    }
    *gDriveIndex = index;
}
