#include "types.h"

extern int gPilotActionIndex, gAimTargetIndex, gRangeOrigin[], gFlightObjects[];
extern int gFlightScale, gMissionHealth[], gMissionError;
extern void clearMissionState(int), computeVelocity(int), initMissionBehavior(int, int);
extern void selectManeuver(int, int), setMissionActions(int, int);
extern void placeSpecialObject(int, int, int, int); /* PROTO: five trailing arguments occupy outgoing stack slots */

#define W(base, off) (*(int *)((int)(base) + (off)))
#define DATA ((u8 *)0x801f2000)
#define ANGLE() do { \
    temp = (value << 1) + value; \
    value = (temp << 4) - temp; \
    value <<= 7; \
} while (0)
#define READ_COORD() do { \
    value = src[1]; \
    temp = src[0]; \
    value <<= 8; \
    temp |= value; \
    value = src[2]; \
    a = W(slot, 0); \
    src += 4; \
    value <<= 16; \
    temp |= value; \
    temp <<= 12; \
} while (0)

void loadMissionPlacement(void) {
    static void *const states[] = {&&plain, &&plain, &&scaled, &&single, &&single,
                                   &&single, &&triple, &&pair, &&plain};
    /* FAKE(asm): preserve the original register allocation */
    register int slot __asm__("$16");
    register u8 *src __asm__("$17");
    register int i __asm__("$18");
    register int list __asm__("$19");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int d __asm__("$7");
    register int attr __asm__("$8");
    register int extra __asm__("$9");
    int args[6]; /* FAKE(stack): store the final five arguments at sp + 16 */
    int pos[4], rot[32];

    gAimTargetIndex = -1;
    gPilotActionIndex = -1;
    value = DATA[1];
    temp = DATA[0];
    value <<= 8;
    temp |= value;
    value = DATA[2];
    a = (int)gRangeOrigin;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value <<= 16;
    temp |= value;
    W(a, 0) = temp << 12;
    value = DATA[5];
    temp = DATA[4];
    value <<= 8;
    temp |= value;
    value = DATA[6];
    value <<= 16;
    temp |= value;
    W(a, 4) = temp << 12;
    value = DATA[9];
    temp = DATA[8];
    value <<= 8;
    temp |= value;
    value = DATA[10];
    value <<= 16;
    temp |= value;
    value = DATA[12];
    W(a, 8) = temp << 12;
    ANGLE();
    W(a, 20) = value;
    value = DATA[13];
    src = DATA + 15;
    ANGLE();
    W(a, 24) = value;
    value = DATA[14];
    i = 1;
    slot = (int)gFlightObjects;
    ANGLE();
    W(a, 28) = value;
    do {
        value = i << 2;
        value += slot;
        a = W(value, 0);
        i++;
        clearMissionState(a);
    } while (i < 64);
    i = 1;
    list = (int)gFlightObjects;
    do {
        temp = *src;
        if (temp == 255) {
            temp = i << 2;
            temp += list;
            value = W(temp, 0);
            W(value, 48) = 0;
            temp = W(temp, 0);
            src++;
            W(temp, 68) = -1;
            continue;
        }
        temp = i << 2;
        temp += list;
        a = W(temp, 0);
        W(a, 48) = 1;
        a = W(temp, 0);
        temp = gFlightScale;
        value = 1250;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        temp <<= 12;
        temp /= value;
        if (temp < 0) temp += 15;
        temp >>= 4;
        value = (temp << 1) + temp;
        value <<= 13;
        temp = 240;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        W(a, 88) = value / temp;
        value = i << 2;
        a = value + list;
        value = *src;
        temp = W(a, 0);
        src++;
        W(temp, 0) = value;
        temp = W(a, 0);
        value = *src;
        W(temp, 36) = value;
        temp = W(a, 0);
        value = W(temp, 36);
        value <<= 2;
        value = W(gMissionHealth, value);
        src++;
        W(temp, 68) = value;
        value = *src;
        temp = W(a, 0);
        src++;
        W(temp, 40) = value;
        value = *src;
        temp = W(a, 0);
        src++;
        W(temp, 52) = value;
        temp = *src;
        if (temp == 2) {
            value = W(a, 0);
            temp = 1;
            W(value, 60) = temp;
            value = W(a, 0);
            W(value, 56) = 0;
        } else {
            temp = i << 2;
            temp += list;
            a = W(temp, 0);
            value = *src;
            W(a, 60) = value;
            temp = W(temp, 0);
            W(temp, 56) = 1;
        }
        src++;
        slot = i << 2;
        slot += list;
        __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
        value = *src;
        temp = W(slot, 0);
        src++;
        W(temp, 352) = value;
        a = W(slot, 0);
        b = *src++;
        initMissionBehavior(a, b);
        READ_COORD();
        W(a, 72) = temp;
        READ_COORD();
        W(a, 76) = temp;
        READ_COORD();
        W(a, 80) = temp;
        value = *src++;
        a = W(slot, 0);
        ANGLE();
        W(a, 92) = value;
        value = *src++;
        a = W(slot, 0);
        ANGLE();
        W(a, 96) = value;
        value = *src;
        a = W(slot, 0);
        ANGLE();
        W(a, 100) = value;
        temp = W(slot, 0);
        W(temp, 140) = W(temp, 92);
        temp = W(slot, 0);
        W(temp, 144) = W(temp, 96);
        temp = W(slot, 0);
        W(temp, 148) = W(temp, 100);
        a = W(slot, 0);
        src++;
        computeVelocity(a + 72);
        a = W(slot, 0);
        b = *src++;
        selectManeuver(a, b);
        value = W(slot, 0);
        W(value, 356) = 0;
        value = W(slot, 0);
        W(value, 360) = 0;
        value = W(slot, 0);
        W(value, 364) = 0;
        temp = *src;
        value = 8;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        if ((unsigned)value < (unsigned)temp) goto fallback; /* FAKE(goto): preserve the shared control path */
        value = temp << 2;
        goto **(void **)((char *)states + value); /* FAKE(goto): reproduce the indexed state dispatch */
plain:
        value = i << 2;
        value += list;
        a = W(value, 0);
        b = *src++;
        setMissionActions(a, b);
        continue;
scaled:
        slot = i << 2;
        slot += list;
        __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
        a = W(slot, 0);
        b = *src++;
        setMissionActions(a, b);
        READ_COORD();
        W(a, 356) = temp;
        goto coords; /* FAKE(goto): preserve the shared control path */
single:
        slot = i << 2;
        slot += list;
        __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
        a = W(slot, 0);
        b = *src++;
        setMissionActions(a, b);
        value = *src;
        temp = W(slot, 0);
        src++;
        W(temp, 356) = value;
        continue;
triple:
        slot = i << 2;
        slot += list;
        __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
        a = W(slot, 0);
        b = *src++;
        setMissionActions(a, b);
        value = *src;
        temp = W(slot, 0);
        src++;
        W(temp, 356) = value;
coords:
        READ_COORD();
        W(a, 360) = temp;
        READ_COORD();
        W(a, 364) = temp;
        continue;
pair:
        slot = i << 2;
        slot += list;
        __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
        a = W(slot, 0);
        b = *src++;
        setMissionActions(a, b);
        value = *src;
        temp = W(slot, 0);
        src++;
        W(temp, 356) = value;
        value = *src;
        temp = W(slot, 0);
        src++;
        W(temp, 360) = value;
        continue;
fallback:
        value = i << 2;
        value += list;
        setMissionActions(W(value, 0), 0);
        src++;
        gMissionError = 258;
    } while (++i < 24);
    if (i >= 64) return;
    slot = (int)gFlightObjects;
    do {
        temp = *src;
        if (temp == 255) {
            temp = i << 2;
            temp += slot;
            value = W(temp, 0);
            W(value, 48) = 0;
            temp = W(temp, 0);
            src++;
            W(temp, 68) = -1;
            continue;
        }
        b = *src++;
        c = *src++;
        d = *src++;
        temp = src[0];
        value = src[1];
        src += 2;
        attr = *src++;
        value <<= 8;
        extra = temp | value;
        temp = *src;
        c += 32;
        if (temp == 2) {
            value = i << 2;
            value += slot;
            value = W(value, 0);
            a = 1;
            W(value, 56) = 0;
        } else {
            value = i << 2;
            value += slot;
            temp = W(value, 0);
            a = *src;
            W(temp, 56) = 1;
        }
        src++;
        value = src[1];
        temp = src[0];
        value <<= 8;
        temp |= value;
        value = src[2];
        src += 4;
        __asm__("" : "=r"(src) : "0"(src)); /* FAKE(asm): preserve load and argument order */
        value <<= 16;
        temp |= value;
        pos[0] = temp << 12;
        value = src[1];
        temp = src[0];
        value <<= 8;
        temp |= value;
        value = src[2];
        src += 4;
        __asm__("" : "=r"(src) : "0"(src)); /* FAKE(asm): preserve load and argument order */
        value <<= 16;
        temp |= value;
        pos[1] = temp << 12;
        value = src[1];
        temp = src[0];
        value <<= 8;
        temp |= value;
        value = src[2];
        src += 4;
        __asm__("" : "=r"(src) : "0"(src)); /* FAKE(asm): preserve load and argument order */
        value <<= 16;
        temp |= value;
        pos[2] = temp << 12;
        value = *src++;
        ANGLE();
        rot[0] = value;
        value = *src++;
        ANGLE();
        rot[1] = value;
        value = *src++;
        args[0] = extra;
        args[1] = attr;
        args[2] = a;
        a = i;
        __asm__("" : : "r"(a)); /* FAKE(asm): preserve load and argument order */
        ANGLE();
        rot[2] = value;
        args[3] = (int)pos;
        args[4] = (int)rot;
        placeSpecialObject(a, b, c, d);
    } while (++i < 64);
}
