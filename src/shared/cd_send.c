#define DRIVE_COMMAND volatile
#include "drive_poll.h"

extern int gCdDebug, gParameterCounts[], gClearsReady[];
extern char gCdCommandFormat[], gCdMissingParameter[];
extern u8 gDrivePosition[];
extern volatile u8 *gDriveIndex, *gDrivePort1, *gDrivePort2;
int cdWaitCommand(int, u8 *);

int cdSendCommand(u8 cmd, u8 *param, u8 *result, int fast) {
    int i;
    if (gCdDebug >= 2)
        bootPrintf(gCdCommandFormat, gCdCommands[cmd]);
    if (gParameterCounts[cmd] && !param) {
        if (gCdDebug > 0)
            bootPrintf(gCdMissingParameter, gCdCommands[cmd]);
        return -2;
    }
    if (cmd == 2) {
        for (i = 0; i < 4; i++)
            gDrivePosition[i] = param[i];
    }
    cdWaitCommand(0, 0);
    gDriveSync = 0;
    if (gClearsReady[cmd])
        gDriveReady = 0;
    *gDriveIndex = 0;
    for (i = 0; i < gParameterCounts[cmd]; i++)
        *gDrivePort2 = *param++;
    *gDrivePort1 = gDriveCommand = cmd;
    if (fast)
        return 0;
    startTimeout();
    while (!gDriveSync) {
        if (timedOut())
            return -1;
        pollDrive();
    }
    copyResult(result, gDriveSyncResult);
    return gDriveSync == 5 ? -1 : 0;
}
