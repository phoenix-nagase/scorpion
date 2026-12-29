#include "cd.h"

extern int gCdStatus, gDiscId, gDriveDiscId;
extern char gDiscOpenMessage[];
int bootPrintf(const char *, ...);
int cdSendCommand(u8, u8 *, u8 *, int);
int VSync(int);
int cdInitDrive(void);

int cdCheckDisc(void) {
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
