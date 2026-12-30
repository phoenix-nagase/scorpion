#include "types.h"

extern int gSelectedWingman;
extern int *gMissionModels, *gPlayerModels, *gWingmanModels, *gGridModels;
extern void GsMapModelingData(void *);

void mapFlightModels(void) {
    volatile int pad[4]; /* FAKE(pad): retain the original frame */
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$16");
    register int offset __asm__("$17");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");

    value = (int)gMissionModels;
    __asm__("" : "=r"(value) : "0"(value) : "$16", "$17", "$31"); /* FAKE(asm): preserve load and argument order */
    temp = value;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value = *(int *)value;
    i = 0;
    if (value) do {
        value = (i << 2) + temp;
        a = *(int *)(value + 4);
        GsMapModelingData((void *)(a + 4));
        temp = (int)gMissionModels;
        value = *(int *)temp;
        i++;
    } while ((unsigned)i < (unsigned)value);
    value = (int)gGridModels;
    temp = value;
    __asm__("" : "=r"(temp) : "0"(temp) : "$16"); /* FAKE(asm): preserve load and argument order */
    value = *(int *)value;
    value -= 4;
    i = 0;
    if (value) do {
        value = (i << 2) + temp;
        a = *(int *)(value + 4);
        GsMapModelingData((void *)(a + 4));
        temp = (int)gGridModels;
        value = *(int *)temp;
        i++;
        value -= 4;
    } while ((unsigned)i < (unsigned)value);
    i = 0;
    do {
        value = (int)gPlayerModels;
        offset = i << 2;
        value = offset + value;
        a = *(int *)(value + 4);
        GsMapModelingData((void *)(a + 4));
        value = gSelectedWingman;
        i++;
        if (value >= 0) {
            value = (int)gWingmanModels;
            value = offset + value;
            a = *(int *)(value + 4);
            GsMapModelingData((void *)(a + 4));
        }
    } while (i < 3);
}
