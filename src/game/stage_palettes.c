#include "types.h"

extern int gTrailFrame, gCampaignStage, gMissionMode, gRangeOriginY, gRangeOriginZ;
extern u16 gTrailPaletteOdd[], gTrailPaletteEven[], gStagePalettes[], gStagePulse[], gStageCycle[], gStageCycleDefaults[];
extern void LoadImage(short *, void *), createSpecialObject(int, int, int);

void updateStagePalettes(void) {
    static void *const stages[] = {
        &&cycle, &&done, &&done, &&done, &&spawn, &&done, &&done, &&done,
        &&done, &&done, &&done, &&flash, &&done, &&flash, &&done, &&spawn
    };
    short rect[4];
    volatile int pad[2]; /* FAKE(pad): retain the original frame */
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");

    rect[0] = 192;
    rect[1] = 480;
    rect[2] = 16;
    rect[3] = 1;
    if (gTrailFrame & 1) {
        LoadImage(rect, gTrailPaletteOdd);
        __asm__(""); /* FAKE(asm): preserve load and argument order */
    } else LoadImage(rect, gTrailPaletteEven);
    value = gCampaignStage;
    temp = value - 3;
    value = 15;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)temp > (unsigned)value) goto done; /* FAKE(goto): preserve the shared control path */
    value = temp << 2;
    goto **(void **)((char *)stages + value); /* FAKE(goto): reproduce the indexed state dispatch */
cycle:
        rect[0] = 16;
        rect[1] = 489;
        rect[2] = 4;
        rect[3] = 1;
        value = gTrailFrame;
        __asm__("" : "=r"(value) : "0"(value) : "$3"); /* FAKE(asm): preserve load and argument order */
        temp = 3;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        b = value % temp;
        a = (int)rect;
        value = (int)gStagePalettes;
        __asm__("" : "=r"(a), "=r"(value) : "0"(a), "1"(value)); /* FAKE(asm): preserve load and argument order */
        b <<= 3;
        LoadImage((short *)a, (void *)(b + value));
        value = gTrailFrame;
        if (value & 16) {
            value = *(u16 *)&gTrailFrame;
            temp = (int)gStagePulse;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            value = (value & 15) ^ 15;
        } else {
            value = *(u16 *)&gTrailFrame;
            temp = (int)gStagePulse;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            value &= 15;
        }
        ((short *)temp)[0] = value;
        ((short *)temp)[1] = value << 1;
        rect[0] = 94;
        rect[1] = 482;
        rect[2] = 2;
        rect[3] = 1;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        LoadImage(rect, gStagePulse);
        a = 0;
        c = (int)gStageCycle;
        b = (int)gStageCycleDefaults;
        __asm__("" : "=r"(b), "=r"(c) : "0"(b), "1"(c)); /* FAKE(asm): preserve load and argument order */
        do {
            value = a << 1;
            temp = value + c;
            value += b;
            value = *(u16 *)value;
            a++;
            *(short *)temp = value;
        } while (a < 16);
        value = gTrailFrame;
        __asm__("" : "=r"(value) : "0"(value) : "$4", "$5"); /* FAKE(asm): preserve load and argument order */
        a = (int)rect;
        b = (int)gStageCycle;
        __asm__("" : "=r"(b), "=r"(a) : "0"(b), "1"(a)); /* FAKE(asm): preserve load and argument order */
        value = ((unsigned)value >> 1) & 30;
        *(short *)((int)gStageCycle + value) = 0;
        rect[0] = 128;
        rect[1] = 481;
        rect[2] = 16;
        rect[3] = 1;
        LoadImage((short *)a, (void *)b);
        goto done; /* FAKE(goto): preserve the shared control path */
flash:
        rect[0] = 16;
        rect[1] = 489;
        rect[2] = 4;
        rect[3] = 1;
        value = gTrailFrame;
        __asm__("" : "=r"(value) : "0"(value) : "$3"); /* FAKE(asm): preserve load and argument order */
        temp = 3;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        b = value % temp;
        a = (int)rect;
        value = (int)gStagePalettes;
        __asm__("" : "=r"(a), "=r"(value) : "0"(a), "1"(value)); /* FAKE(asm): preserve load and argument order */
        b <<= 3;
        LoadImage((short *)a, (void *)(b + value));
        goto done; /* FAKE(goto): preserve the shared control path */
spawn:
        rect[0] = 16;
        rect[1] = 489;
        rect[2] = 4;
        rect[3] = 1;
        value = gTrailFrame;
        __asm__("" : "=r"(value) : "0"(value) : "$3"); /* FAKE(asm): preserve load and argument order */
        temp = 3;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        b = value % temp;
        a = (int)rect;
        value = (int)gStagePalettes;
        __asm__("" : "=r"(a), "=r"(value) : "0"(a), "1"(value)); /* FAKE(asm): preserve load and argument order */
        b <<= 3;
        LoadImage((short *)a, (void *)(b + value));
        if (gTrailFrame & 31) goto done; /* FAKE(goto): preserve the shared control path */
        temp = 0xFEC70000;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        a = (int)&gRangeOriginY;
        __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        value = *(int *)a;
        temp |= 0x8000;
        if (value >= temp || gMissionMode >= 2) goto done; /* FAKE(goto): preserve the shared control path */
        c = 0xFA0000;
        value = gRangeOriginZ;
        a = *(int *)(a - 4);
        __asm__("" : "=r"(a), "=r"(value) : "0"(a), "1"(value) : "$5"); /* FAKE(asm): preserve load and argument order */
        b = 0xFE890000;
        createSpecialObject(a, b, value + c);
        goto done; /* FAKE(goto): preserve the shared control path */
done:
    return;
}
