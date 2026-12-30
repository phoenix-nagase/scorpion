#include "types.h"

extern int *gDiscBase;
extern int gVsMissionIndex, gVersusFlags, gMissionField1C;
extern int gTwistCenters[], gTwistLowerRanges[], gTwistUpperRanges[];
extern int gFlightControls[][14], gVsButtonLayout[], gUseNegcon[];

void initVersusControls(void) {
    register int *state __asm__("$3") = gDiscBase; /* FAKE(asm): preserve register allocation */
    register int *settings __asm__("$9"); /* FAKE(asm): preserve register allocation */
    register int i __asm__("$8"); /* FAKE(asm): preserve register allocation */
    register int j __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int (*controls)[14] __asm__("$12"); /* FAKE(asm): preserve register allocation */
    register int *upper __asm__("$11"); /* FAKE(asm): preserve register allocation */
    register int one __asm__("$10"); /* FAKE(asm): preserve register allocation */
    register int offset __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int *player __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int mode __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int *dest __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register u16 *src __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int *center __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int *minRange __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register int *input __asm__("$5"); /* FAKE(asm): preserve register allocation */

    register int row __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int temp __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int off __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int *lower __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int *to __asm__("$3"); /* FAKE(asm): preserve register allocation */

    gVsMissionIndex = 21;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    settings = gDiscBase;
    temp = state[82];
    i = 0;
    controls = gFlightControls;
    gVersusFlags = temp;
    temp = state[7];
    upper = gTwistUpperRanges;
    one = 1;
    gMissionField1C = temp;
    for (; i < 2; i++) {
        offset = i * 120;
        player = (int *)((i << 2) + (int)settings);
        row = player[5];
        offset = (offset + i) << 3;
        *(int *)((u8 *)gVsButtonLayout + offset) = row;
        mode = player[3];
        j = 0;
        row = i << 3;
        *(int *)((u8 *)gUseNegcon + offset) = mode;
        temp = *(int *)((u8 *)gVsButtonLayout + offset);
        row -= i;
        mode = (mode << 1) | temp;
        temp = row << 3;
        dest = (int *)(temp + (int)controls);
        row = (row << 4) + (int)settings;
        row += 32;
        temp = mode * 28;
        src = (u16 *)(temp + row);
        for (; j < 14;  ) {
            row = j << 2;
            temp = src[j];
            to = (int *)(row + (int)dest);
            j++;
            *to = temp;
        }
        center = gTwistCenters;
        off = i << 2;
        center = (int *)(off + (int)center);
        input = (int *)(off + (int)settings);
        temp = input[64];
        lower = gTwistLowerRanges;
        minRange = (int *)(off + (int)lower);
        *center = temp;
        *minRange = (*center - input[66]) / 2;
        temp = input[68];
        row = *center;
        off += (int)upper;
        *(int *)off = (temp - row) / 2;
        if (!*minRange)
            *minRange = one;
        row = (i << 2) + (int)upper;
        if (!*(int *)row)
            *(int *)row = one;
    }
}
