extern int gFlightObjects[], gAimTable, gTintCounter;
extern short gHudLabelPos[], gAimOffsetX, gAimOffsetY;
extern unsigned char gHudShortLabel[], gHudLongLabel[];
extern int gHudWarningTick[], gHudWarningPair[], gHudTimerPair[];
extern int gHudStatePair[], gAimWarningLimit, gGaugeValue[];
extern int gAmmoWarningTimer, gAmmoWarning;

extern int checkOpponentAngle(int, int);
extern int headOnOpponent(int, int);
extern void playSoundCueAlt(int, int, int);
extern void stopSoundCue(int);
extern void GsSortSprite(unsigned char *, int, int);

int drawHudWarnings(int player) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int slot __asm__("$16") = player;
    register int stride __asm__("$17");
    register int left __asm__("$18"), right __asm__("$19");
    register int label __asm__("$20") = -1;
    volatile int pad[4]; /* FAKE(pad): retain the original frame */

    if (!slot) {
        __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
        left = 127;
        right = 0;
    } else {
        left = 0;
        right = 127;
    }

    a = (int)gHudLabelPos;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value = *(unsigned short *)a;
    temp = (unsigned short)gAimOffsetX;
    b = (int)gHudShortLabel + 4;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    *(short *)b = value + temp;
    value = *(unsigned short *)(a + 4);
    temp = (unsigned short)gAimOffsetY;
    *(short *)(b + 2) = value + temp;
    temp = slot * 4;
    value = *(int *)((int)gFlightObjects + temp);
    value = *(int *)(value + 28);
    if (value || *(int *)((int)gHudWarningPair + temp)) {
        value = (int)gHudWarningPair;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        temp = slot * 4;
        temp += value;
        if (!*(int *)temp) *(int *)temp = 120;
        value = slot * 4;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = *(int *)((int)gHudWarningPair + value);
        temp = 60;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = value % temp;
        if (!temp) playSoundCueAlt(85, left, right);
        temp = (int)gHudWarningPair;
        a = slot * 4;
        temp += a;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = *(int *)temp - 1;
        goto saveDelay; /* FAKE(goto): preserve the shared control path */
    }

    a = slot * 4;
    value = *(int *)((int)gFlightObjects + a);
    temp = *(int *)(value + 268);
    value = 1;
    if (temp == value) {
        value = *(int *)((int)gHudTimerPair + a);
        label = 0;
        if (!(value & 16)) {
            *(int *)((int)gHudWarningTick + a) = 0;
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = slot * 4;
        value = *(int *)((int)gHudWarningTick + value);
        temp = 90;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = value % temp;
        if (!temp) {
            a = 81;
        } else {
            value = slot * 4;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = *(int *)((int)gHudWarningTick + value);
            temp = 45;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            temp = value % temp;
            if (temp != 0) goto advance0; /* FAKE(goto): preserve the shared control path */
            a = 84;
        }
        playSoundCueAlt(a, left, right);
advance0:
        temp = (int)gHudWarningTick;
        a = slot * 4;
        temp += a;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = *(int *)temp + 1;
saveDelay:
        *(int *)temp = value;
        *(int *)((int)gHudTimerPair + a) = 16;
        goto done; /* FAKE(goto): preserve the shared control path */
    }

    stride = slot * 4;
    a = *(int *)((int)gFlightObjects + stride);
    value = *(int *)(a + 16);
    temp = (int)gFlightObjects;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    if (value >= 0) {
        value <<= 2;
        value += temp;
        b = *(int *)value;
        if (!checkOpponentAngle(a, b)) goto done; /* FAKE(goto): preserve the shared control path */
        value = *(int *)((int)gHudTimerPair + stride);
        label = 1;
        if (!(value & 2)) {
            *(int *)((int)gHudWarningTick + stride) = 0;
            playSoundCueAlt(6, left, right);
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = slot * 4;
        value = *(int *)((int)gHudWarningTick + value);
        temp = 45;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = value % temp;
        if (!temp) playSoundCueAlt(81, left, right);
        temp = (int)gHudWarningTick;
        a = slot * 4;
        temp += a;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = *(int *)temp + 1;
        *(int *)temp = value;
        *(int *)((int)gHudTimerPair + a) = 2;
        goto done; /* FAKE(goto): preserve the shared control path */
    }

    temp = slot * 4;
    value = *(int *)((int)gFlightObjects + temp);
    value = *(int *)(value + 20);
    if (value >= 0) {
        value = *(int *)((int)gHudTimerPair + temp);
        label = 2;
        if (!(value & 1)) {
            *(int *)((int)gHudWarningTick + temp) = 0;
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = slot * 4;
        value = *(int *)((int)gHudWarningTick + value);
        temp = 45;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = value % temp;
        if (!temp) playSoundCueAlt(80, left, right);
        temp = (int)gHudWarningTick;
        a = slot * 4;
        temp += a;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = *(int *)temp + 1;
        *(int *)temp = value;
        *(int *)((int)gHudTimerPair + a) = 1;
        goto done; /* FAKE(goto): preserve the shared control path */
    }

    if (*(int *)((int)gHudStatePair + temp)) {
        value = *(int *)((int)gHudTimerPair + temp);
        label = 3;
        if (!(value & 4)) {
            *(int *)((int)gHudWarningTick + temp) = 0;
            goto advance3; /* FAKE(goto): preserve the shared control path */
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = slot * 4;
        temp = *(int *)((int)gHudWarningTick + value);
        if (temp < 90) goto advance3; /* FAKE(goto): preserve the shared control path */
        value = 90;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        temp %= value;
        if (!temp) {
            a = 81;
        } else {
            value = slot * 4;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = *(int *)((int)gHudWarningTick + value);
            temp = 45;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            temp = value % temp;
            if (temp != 0) goto advance3; /* FAKE(goto): preserve the shared control path */
            a = 82;
        }
        playSoundCueAlt(a, left, right);
advance3:
        temp = (int)gHudWarningTick;
        a = slot * 4;
        temp += a;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = *(int *)temp + 1;
        *(int *)temp = value;
        *(int *)((int)gHudTimerPair + a) = 4;
        goto done; /* FAKE(goto): preserve the shared control path */
    }

    b = slot * 4;
    temp = gAimWarningLimit;
    a = *(int *)((int)gFlightObjects + b);
    value = (temp << 5) - temp;
    value = (value << 2) + temp;
    temp = value << 2;
    value += temp;
    temp = *(int *)(a + 76);
    value = -(value << 2);
    if (value >= temp) {
        value = *(int *)((int)gHudTimerPair + b);
        label = 4;
        if (!(value & 64)) {
            *(int *)((int)gHudWarningTick + b) = 0;
            goto advance4; /* FAKE(goto): preserve the shared control path */
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = slot * 4;
        temp = *(int *)((int)gHudWarningTick + value);
        if (temp < 120) goto advance4; /* FAKE(goto): preserve the shared control path */
        value = 120;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        temp %= value;
        if (!temp) {
            a = 81;
        } else {
            value = slot * 4;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = *(int *)((int)gHudWarningTick + value);
            temp = 120;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            temp = value % temp;
            if (temp != 45) goto advance4; /* FAKE(goto): preserve the shared control path */
            a = 86;
        }
        playSoundCueAlt(a, left, right);
advance4:
        temp = (int)gHudWarningTick;
        a = slot * 4;
        temp += a;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = *(int *)temp + 1;
        *(int *)temp = value;
        *(int *)((int)gHudTimerPair + a) = 64;
        goto done; /* FAKE(goto): preserve the shared control path */
    }

    value = (slot << 4) - slot;
    value = (value << 3) + slot;
    value <<= 3;
    value = *(int *)((int)gGaugeValue + value);
    if ((unsigned)(value - 1) < 450) {
        temp = slot * 4;
        value = *(int *)((int)gHudTimerPair + temp);
        label = 5;
        if (!(value & 8)) {
            *(int *)((int)gHudWarningTick + temp) = 0;
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = slot * 4;
        value = *(int *)((int)gHudWarningTick + value);
        temp = 90;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = value % temp;
        if (!temp) {
            a = 81;
        } else {
            value = slot * 4;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = *(int *)((int)gHudWarningTick + value);
            temp = 45;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            temp = value % temp;
            if (temp != 0) goto advance5; /* FAKE(goto): preserve the shared control path */
            a = 83;
        }
        playSoundCueAlt(a, left, right);
advance5:
        temp = (int)gHudWarningTick;
        a = slot * 4;
        temp += a;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = *(int *)temp + 1;
        *(int *)temp = value;
        *(int *)((int)gHudTimerPair + a) = 8;
        goto done; /* FAKE(goto): preserve the shared control path */
    }
    value = slot * 4;
    a = *(int *)((int)gFlightObjects + value);
    value = *(int *)(a + 12);
    temp = (int)gFlightObjects;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    if (value >= 0) {
        value <<= 2;
        value += temp;
        b = *(int *)value;
        if (!headOnOpponent(a, b)) goto done; /* FAKE(goto): preserve the shared control path */
        label = 6;
        goto done; /* FAKE(goto): preserve the shared control path */
    }
    gHudTimerPair[slot] = 0;

done:
    value = gHudTimerPair[slot];
    if (!(value & 2)) stopSoundCue(6);
    if (label >= 0 && (gTintCounter & 2)) {
        if (label >= 6) {
            a = (int)gHudShortLabel + 14;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            temp = label - 6;
            value = (temp << 2) + temp;
            *(unsigned char *)a = value << 3;
            *(unsigned char *)(a + 1) = 80;
        } else {
            temp = label << 2;
            value = (int)gHudShortLabel + 14;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            temp += label;
            *(unsigned char *)value = temp << 3;
            *(unsigned char *)(value + 1) = 72;
        }
        b = gAimTable;
        GsSortSprite(gHudShortLabel, b, 1);
    }

    if (!gGaugeValue[slot * 242]) {
        temp = 3;
        value = gTintCounter;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = value % temp;
        if (temp) {
            value = 64;
            a = (int)gHudLongLabel + 8;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            *(short *)a = value;
            *(unsigned char *)(a + 6) = 176;
            *(unsigned char *)(a + 7) = 80;
            *(short *)(a - 4) = -32;
            b = gAimTable;
            GsSortSprite((unsigned char *)(a - 8), b, 1);
            return label;
        }
    }
    if (gAmmoWarningTimer) {
        temp = 3;
        value = gTintCounter;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = value % temp;
        if (temp) {
            value = 1;
            temp = gAmmoWarning;
            if (temp == value) goto first; /* FAKE(goto): preserve the shared control path */
            if (temp == 2) goto second; /* FAKE(goto): preserve the shared control path */
            goto draw; /* FAKE(goto): preserve the shared control path */
first:
            value = 40;
            goto write; /* FAKE(goto): preserve the shared control path */
second:
            value = 120;
write:
            gHudLongLabel[14] = value;
draw:
            b = gAimTable;
            GsSortSprite(gHudLongLabel, b, 1);
            gAmmoWarningTimer--;
        }
    }
    return label;
}
