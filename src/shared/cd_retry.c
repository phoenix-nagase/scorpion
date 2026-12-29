#include "request.h"

extern u8 gDrivePosition[];
extern char gReadRetryFormat[];
extern int gCdStatus, gDiscId, gDriveDiscId;
extern char gDiscOpenMessage[];
int bootPrintf(const char *, ...);
int cdSendCommand(u8, u8 *, u8 *, int);
int VSync(int);
int cdInitDrive(void);

static inline int cdCheckDisc(void) {
    while (gCdStatus & 0x10) {
        bootPrintf(gDiscOpenMessage);
        cdSendCommand(1, 0, 0, 0);
        VSync(60);
    }
    if (gDiscId != gDriveDiscId) {
        gDiscId = gDriveDiscId;
        cdInitDrive();
    }
    return 0;
}

int retryCdRead(void) {
    while (gCdRequest.retries && gCdRequest.remaining < 0) {
        bootPrintf(gReadRetryFormat, gCdRequest.retries, gDrivePosition[0], gDrivePosition[1], gDrivePosition[2]);
        if (gCdStatus & 0x10)
            cdCheckDisc();
        else if (!cdSendCommand(8, 0, 0, 0) && !cdSendCommand(2, gDrivePosition, 0, 0) && beginCdRead() >= 0)
            return gCdRequest.remaining;
    }
    return gCdRequest.remaining = -1;
}
