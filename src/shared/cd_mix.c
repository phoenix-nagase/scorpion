#include "cd.h"

extern volatile u8 *gDriveIndex, *gDrivePort1, *gDrivePort2, *gDrivePort3;
int cdWaitCommand(int, u8 *);

int cdSetMix(u8 *mix) {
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
