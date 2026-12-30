extern int gPilotActionIndex, gAimTargetIndex, *gFlightObjects[];
extern int doMissionActionThree(int *), doMissionActionSix(int *), rejoinMissionRoute(int *), doMissionActionSeven(int *);
extern int rejoinEscortPair(int *), doMissionActionFive(int *), rejoinEscort(int *), doMissionActionTwo(int *), returnToCenter(int *);
extern int findOpponent(int *, int *), horizontalDistance(int *, int *);
extern int selectFreeOpponent(int *), isWithinAimCone(int *, int *);

#define FIELD(off) p[(off) / 4]

void choosePilotState(int *object) {
    /* FAKE(asm): preserve the original register allocation */
    register int *p __asm__("$16") = object;
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int *a __asm__("$4");
    register int *b __asm__("$5");
    volatile int pad[2]; /* FAKE(pad): retain the original frame */
    int index[2];
    int point[50];

    value = FIELD(72);
    temp = 0x72beffff;
    __asm__("" : : "r"(temp)); /* FAKE(asm): preserve load and argument order */
    if (value < 0) value = -value;
    if (value > temp) goto boundary; /* FAKE(goto): preserve the shared control path */
    value = FIELD(80);
    if (value < 0) value = -value;
    if (value > temp) {
boundary:
        FIELD(24) = -1;
        FIELD(0x170) = (int)returnToCenter;
        FIELD(0x10c) = 0;
        goto clear; /* FAKE(goto): preserve the shared control path */
    }
    value = findOpponent(p, index);
    temp = 0xb4ff;
    temp = temp < value;
    if (temp) {
        temp = 1;
        value = FIELD(0x10c);
        if (value == temp) return;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        FIELD(24) = -1;
        FIELD(12) = -1;
        goto state; /* FAKE(goto): preserve the shared control path */
    }
    temp = FIELD(0x178);
    a = p + 18;
    if (temp == (int)doMissionActionThree || temp == (int)doMissionActionSix ||
        temp == (int)rejoinMissionRoute || temp == (int)doMissionActionSeven ||
        temp == (int)rejoinEscortPair || temp == (int)doMissionActionFive ||
        temp == (int)rejoinEscort) {
        b = gFlightObjects[FIELD(0x164)];
        value = horizontalDistance(a, b + 18);
        temp = 0xbfff;
        temp = temp < value;
        if (temp) goto rejoin; /* FAKE(goto): preserve the shared control path */
    }
    temp = FIELD(0x178);
    if (temp == (int)doMissionActionTwo) {
        a = p + 18;
        point[0] = FIELD(0x164);
        point[1] = FIELD(0x168);
        value = FIELD(0x16c);
        b = point;
        __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
        point[2] = value;
        value = horizontalDistance(a, b);
        temp = 0xbfff;
        temp = temp < value;
        if (temp) goto rejoin; /* FAKE(goto): preserve the shared control path */
    }
    if (FIELD(32)) goto rejoin; /* FAKE(goto): preserve the shared control path */
    value = selectFreeOpponent(p);
    if (value >= 0) {
        if (value <= 10240 && isWithinAimCone(p, gFlightObjects[FIELD(24)])) {
            temp = 5;
            __asm__("" : : "r"(temp)); /* FAKE(asm): preserve load and argument order */
            value = FIELD(0x10c);
            if (value == temp) return;
            __asm__("" : : "r"(temp)); /* FAKE(asm): preserve load and argument order */
            value = -1;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            FIELD(12) = value;
            goto state; /* FAKE(goto): preserve the shared control path */
        }
        if (gPilotActionIndex < 0) {
            temp = gAimTargetIndex;
            value = FIELD(8);
            if (temp == value) {
                FIELD(12) = -1;
                __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
                value = FIELD(8);
                FIELD(0x114) = 0;
                gPilotActionIndex = value;
                FIELD(0x10c) = 4;
                return;
            }
        }
        value = FIELD(0x10c);
        temp = 6;
        if (value == temp) return;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        FIELD(12) = -1;
        goto state; /* FAKE(goto): preserve the shared control path */
    }
rejoin:
    FIELD(24) = -1;
    value = FIELD(0x10c);
    temp = 2;
    if (value == temp) return;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
state:
    FIELD(0x10c) = temp;
clear:
    FIELD(0x114) = 0;
}
