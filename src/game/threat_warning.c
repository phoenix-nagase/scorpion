extern int gNearestThreat, gFlightObjects[], gAimWarningFlags, gThreatWarningTicks;
extern int firstFlightObject __asm__("gFlightObjects"); /* FAKE(asm): address the first slot independently */
extern void getAimAngles(int, int, int *);
extern void updateFlightSound(int);

void updateThreatWarning(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    int angles[2];

    value = gNearestThreat;
    if (value <= 0) goto clear; /* FAKE(goto): preserve the shared control path */
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    value = gNearestThreat;
    a = firstFlightObject;
    b = gFlightObjects[value];
    __asm__("" : : "r"(b) : "$6"); /* FAKE(asm): preserve load and argument order */
    c = (int)angles;
    __asm__("" : : "r"(c)); /* FAKE(asm): preserve load and argument order */
    getAimAngles(a + 72, b + 72, (int *)c);
    value = angles[1];
    if (value < 0) {
        value = -value;
        __asm__("" : : "r"(value)); /* FAKE(asm): preserve load and argument order */
    }
    if (value >= 1536) {
        value = gAimWarningFlags;
        if (!(value & 0x10)) {
            gThreatWarningTicks = 0;
        } else {
            temp = gThreatWarningTicks;
            value = 30;
            if (temp == value) updateFlightSound(12);
            gThreatWarningTicks++;
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gAimWarningFlags;
        temp = ~0x1f0;
        value = (value & temp) | 0x10;
        goto store; /* FAKE(goto): preserve the shared control path */
    }
    value = angles[1];
    if ((unsigned)(value + 1535) < 1024) {
        value = gAimWarningFlags;
        if (!(value & 0x20)) {
            gThreatWarningTicks = 0;
        } else {
            temp = gThreatWarningTicks;
            value = 30;
            if (temp == value) updateFlightSound(13);
            gThreatWarningTicks++;
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gAimWarningFlags;
        temp = ~0x1f0;
        value = (value & temp) | 0x20;
        goto store; /* FAKE(goto): preserve the shared control path */
    }
    value = angles[1];
    if ((unsigned)(value - 512) < 1024) {
        value = gAimWarningFlags;
        if (!(value & 0x40)) {
            gThreatWarningTicks = 0;
        } else {
            temp = gThreatWarningTicks;
            value = 30;
            if (temp == value) updateFlightSound(14);
            gThreatWarningTicks++;
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gAimWarningFlags;
        temp = ~0x1f0;
        value = (value & temp) | 0x40;
        goto store; /* FAKE(goto): preserve the shared control path */
    }
    value = angles[1];
    if (value < 0) {
        value = -value;
        __asm__("" : : "r"(value)); /* FAKE(asm): preserve load and argument order */
    }
    if (value > 512) goto clear; /* FAKE(goto): preserve the shared control path */
    value = angles[0];
    if ((unsigned)(value - 302) < 1444) {
        value = gAimWarningFlags;
        if (!(value & 0x80)) {
            gThreatWarningTicks = 0;
        } else {
            temp = gThreatWarningTicks;
            value = 30;
            if (temp == value) updateFlightSound(15);
            gThreatWarningTicks++;
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gAimWarningFlags;
        temp = ~0x1f0;
        value = (value & temp) | 0x80;
        goto store; /* FAKE(goto): preserve the shared control path */
    }
    value = angles[1];
    if (value < 0) {
        value = -value;
        __asm__("" : : "r"(value)); /* FAKE(asm): preserve load and argument order */
    }
    if (value > 512) goto clear; /* FAKE(goto): preserve the shared control path */
    value = angles[0];
    if (value < 0) {
        value = -value;
        __asm__("" : : "r"(value)); /* FAKE(asm): preserve load and argument order */
    }
    if (value <= 512) {
        value = gAimWarningFlags;
        if (!(value & 0x100)) {
            gThreatWarningTicks = 0;
        } else {
            temp = gThreatWarningTicks;
            value = 30;
            if (temp == value) updateFlightSound(16);
            gThreatWarningTicks++;
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gAimWarningFlags;
        temp = ~0x1f0;
        value = (value & temp) | 0x100;
        goto store; /* FAKE(goto): preserve the shared control path */
    }
clear:
    value = gAimWarningFlags;
    temp = ~0x1f0;
    value &= temp;
store:
    gAimWarningFlags = value;
}
