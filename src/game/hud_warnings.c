extern int firstFlightObject __asm__("gFlightObjects"); /* FAKE(asm): address the first slot independently */
extern int gFlightObjects[], gAimTable, gTrailFrame;
extern short gHudLabelPos[], gAimOffsetX, gAimOffsetY;
extern unsigned char gHudShortLabel[], gHudLongLabel[];
extern int gHudWarningTick, gHudWarningDelay, gHudWarningState;
extern int gAimWarningCount, gAimWarningLimit, gGaugeValue;
extern int gAmmoWarningTimer, gAmmoWarning;

extern int alignedWithOpponent(int, int);
extern int headOnOpponent(int, int);
extern void playSoundCueAlt(int, int, int);
extern void stopSoundCue(int);
extern void GsSortSprite(unsigned char *, int, int);

int drawHudWarnings(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int label __asm__("$16");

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
    value = firstFlightObject;
    value = *(int *)(value + 28);
    label = -1;
    if (value || gHudWarningDelay) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gHudWarningDelay;
        if (!value) {
            gHudWarningDelay = 300;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = gHudWarningDelay;
        }
        temp = 60;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = value % temp;
        if (!temp) playSoundCueAlt(85, 127, 127);
        value = gHudWarningDelay;
        gHudWarningState = 0;
        gHudWarningDelay = value - 1;
        goto done; /* FAKE(goto): preserve the shared control path */
    }

    value = firstFlightObject;
    temp = *(int *)(value + 268);
    value = 1;
    if (temp == value) {
        value = gHudWarningState;
        label = 0;
        if (!(value & 16)) {
            gHudWarningTick = 0;
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gHudWarningTick;
        temp = 90;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = value % temp;
        if (!temp) {
            a = 81;
        } else {
            temp = 45;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = gHudWarningTick;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            temp = value % temp;
            if (temp != 0) goto advance0; /* FAKE(goto): preserve the shared control path */
            a = 84;
        }
        playSoundCueAlt(a, 127, 127);
advance0:
        gHudWarningTick++;
        gHudWarningState = 16;
        goto done; /* FAKE(goto): preserve the shared control path */
    }

    value = firstFlightObject;
    value = *(int *)(value + 16);
    if (value >= 0) {
        value <<= 2;
        temp = (int)gFlightObjects;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value += temp;
        a = *(int *)temp;
        b = *(int *)value;
        if (!alignedWithOpponent(a, b)) goto done; /* FAKE(goto): preserve the shared control path */
        value = gHudWarningState;
        label = 1;
        if (!(value & 2)) {
            gHudWarningTick = 0;
            playSoundCueAlt(6, 96, 96);
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gHudWarningTick;
        temp = 45;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = value % temp;
        if (!temp) playSoundCueAlt(81, 127, 127);
        gHudWarningTick++;
        gHudWarningState = 2;
        goto done; /* FAKE(goto): preserve the shared control path */
    }

    value = firstFlightObject;
    value = *(int *)(value + 20);
    if (value >= 0) {
        value = gHudWarningState;
        label = 2;
        if (!(value & 1)) {
            gHudWarningTick = 0;
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gHudWarningTick;
        temp = 45;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = value % temp;
        if (!temp) playSoundCueAlt(80, 127, 127);
        gHudWarningTick++;
        gHudWarningState = 1;
        goto done; /* FAKE(goto): preserve the shared control path */
    }

    if (gAimWarningCount) {
        value = gHudWarningState;
        label = 3;
        if (!(value & 4)) {
            gHudWarningTick = 0;
            goto advance3; /* FAKE(goto): preserve the shared control path */
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = gHudWarningTick;
        if (temp < 90) goto advance3; /* FAKE(goto): preserve the shared control path */
        value = 90;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        temp %= value;
        if (!temp) {
            a = 81;
        } else {
            temp = 45;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = gHudWarningTick;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            temp = value % temp;
            if (temp != 0) goto advance3; /* FAKE(goto): preserve the shared control path */
            a = 82;
        }
        playSoundCueAlt(a, 127, 127);
advance3:
        gHudWarningTick++;
        gHudWarningState = 4;
        goto done; /* FAKE(goto): preserve the shared control path */
    }

    temp = gAimWarningLimit;
    a = firstFlightObject;
    value = (temp << 5) - temp;
    value = (value << 2) + temp;
    temp = value << 2;
    value += temp;
    temp = *(int *)(a + 76);
    value = -(value << 2);
    if (value >= temp) {
        value = gHudWarningState;
        label = 4;
        if (!(value & 64)) {
            gHudWarningTick = 0;
            goto advance4; /* FAKE(goto): preserve the shared control path */
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = gHudWarningTick;
        if (temp < 120) goto advance4; /* FAKE(goto): preserve the shared control path */
        value = 120;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        temp %= value;
        if (!temp) {
            a = 81;
        } else {
            temp = 120;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = gHudWarningTick;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            temp = value % temp;
            if (temp != 45) goto advance4; /* FAKE(goto): preserve the shared control path */
            a = 86;
        }
        playSoundCueAlt(a, 127, 127);
advance4:
        gHudWarningTick++;
        gHudWarningState = 64;
        goto done; /* FAKE(goto): preserve the shared control path */
    }

    value = gGaugeValue;
    if ((unsigned)(value - 1) < 450) {
        value = gHudWarningState;
        label = 5;
        if (!(value & 8)) {
            gHudWarningTick = 0;
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gHudWarningTick;
        temp = 90;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = value % temp;
        if (!temp) {
            a = 81;
        } else {
            temp = 45;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = gHudWarningTick;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            temp = value % temp;
            if (temp != 0) goto advance5; /* FAKE(goto): preserve the shared control path */
            a = 83;
        }
        playSoundCueAlt(a, 127, 127);
advance5:
        gHudWarningTick++;
        gHudWarningState = 8;
        goto done; /* FAKE(goto): preserve the shared control path */
    }
    value = firstFlightObject;
    value = *(int *)(value + 12);
    if (value >= 0) {
        value <<= 2;
        temp = (int)gFlightObjects;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value += temp;
        a = *(int *)temp;
        b = *(int *)value;
        if (!headOnOpponent(a, b)) goto done; /* FAKE(goto): preserve the shared control path */
        label = 6;
        goto done; /* FAKE(goto): preserve the shared control path */
    }
    gHudWarningState = 0;

done:
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    value = gHudWarningState;
    if (!(value & 2)) stopSoundCue(6);
    if (label >= 0 && (gTrailFrame & 2)) {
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

    if (!gGaugeValue) {
        temp = 3;
        value = gTrailFrame;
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
        value = gTrailFrame;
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
