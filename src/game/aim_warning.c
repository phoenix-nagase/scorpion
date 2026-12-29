#include "types.h"

extern int gAimWarningLimit, gAimWarningLevel, gAimWarningCount, gAimWarningFlags, gAimWarningTimer;
extern int *gFlightObjects[];
extern void updateFlightSound(int);
extern int scanAimTargets(void);

void updateAimWarning(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");

    temp = gAimWarningLimit;
    value = temp * 5;
    temp = value << 2;
    value += temp;
    temp = gAimWarningLevel;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    value <<= 2;
    value = -value;
    temp = temp < value;
    value = 30;
    if (temp) {
        gAimWarningCount = 0;
    } else {
        temp = gAimWarningCount;
        if (temp == value) goto beep; /* FAKE(goto): share the warning sound path */
        temp = 150;
        __asm__("" : "=r"(temp) : "0"(temp) : "memory"); /* FAKE(asm): reload object fields */
        value = gAimWarningCount;
        value -= 30;
        temp = value % temp;
        if (!temp) {
beep:
            updateFlightSound(1);
        }
        gAimWarningCount++;
    }
    if (gFlightObjects[0][0x10C / 4] == 1) {
        if (!(gAimWarningFlags & 1)) updateFlightSound(4);
        value = gAimWarningFlags;
        value |= 1;
    } else {
        value = gAimWarningFlags;
        temp = -2;
        value &= temp;
    }
    gAimWarningFlags = value;
    if (scanAimTargets()) {
        if (!gAimWarningTimer) {
            updateFlightSound(6);
            __asm__(""); /* FAKE(asm): preserve load and argument order */
        }
        else if (gAimWarningTimer == 150) updateFlightSound(7);
        gAimWarningTimer++;
    } else {
        gAimWarningTimer = 0;
    }
}
