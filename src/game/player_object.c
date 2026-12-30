extern int gPilotActionIndex, gAttackTimer, *gFlightObjects[];
extern void advancePilot(int *), computeVelocity(int *), choosePilotState(int *), firePilotWeapons(int *);
extern int alignedWithOpponent(int *, int *);

#define FIELD(off) p[(off) / 4]

void updatePlayerObject(int *object) {
    /* FAKE(asm): preserve the original register allocation */
    register int *p __asm__("$16") = object;
    register int flags __asm__("$17");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");

    temp = FIELD(28);
    if (temp == 2) FIELD(28) = 0;
    value = FIELD(0x10c);
    if ((unsigned)(value - 8) >= 2) {
        value = FIELD(68);
        if (value < 0) {
            a = -1;
            temp = FIELD(0x10c);
            FIELD(24) = a;
            if (temp == 4) {
                gPilotActionIndex = a;
            }
            gAttackTimer = 3000;
            value = 8;
            goto state; /* FAKE(goto): preserve the shared control path */
        }
        if (!value) {
            temp = FIELD(0x10c);
            a = -1;
            FIELD(24) = a;
            if (temp == 4) {
                gPilotActionIndex = a;
            }
            gAttackTimer = 3000;
            value = 9;
state:
            FIELD(0x10c) = value;
            FIELD(0x114) = 0;
        }
    }
    FIELD(0x140) = 3;
    value = FIELD(0x10c);
    value <<= 2;
    value += (int)p;
    value = *(int *)(value + 0x170);
    flags = ((int (*)(int *))value)(p);
    advancePilot(p);
    if (!(flags & 8)) computeVelocity(p + 18);
    if (flags & 1) {
        FIELD(72) += FIELD(124);
        FIELD(76) += FIELD(128);
        FIELD(80) += FIELD(132);
    }
    value = FIELD(16);
    if (value >= 0 && (flags & 4)) {
        if (!(flags & 1)) goto reset; /* FAKE(goto): preserve the shared control path */
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        if (alignedWithOpponent(p, gFlightObjects[FIELD(16)])) {
reset:
            temp = FIELD(0x10c);
            a = -1;
            if (temp == 4) {
                value = -1;
                __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
                gPilotActionIndex = value;
            }
            value = FIELD(0x10c);
            temp = 3;
            FIELD(24) = a;
            if (value != temp) {
                FIELD(12) = a;
                FIELD(0x10c) = temp;
                FIELD(0x11c) = 0;
                FIELD(0x118) = 0;
                FIELD(0x114) = 0;
                FIELD(0x110) = 0;
            }
        }
    } else if (flags & 2) choosePilotState(p);
    __asm__("" : : "r"(flags)); /* FAKE(asm): preserve load and argument order */
    if (FIELD(68) > 0) {
        temp = FIELD(0x10c);
        __asm__("" : : "r"(temp)); /* FAKE(asm): preserve load and argument order */
        if (temp != 5) firePilotWeapons(p);
    }
}
