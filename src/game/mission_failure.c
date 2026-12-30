extern int gCampaignStage, gSecondFlightObject, gRangeOriginZ;
extern int gObjects[], gFlightObjects[];
extern int gsLengthRoot(int);

int checkMissionFailure(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int i __asm__("$16");
    register int base __asm__("$17");
    register int table __asm__("$18");

    temp = gCampaignStage;
    __asm__("" : : "r"(temp) : "$2", "$17", "$18", "$31"); /* FAKE(asm): preserve load and argument order */
    switch (temp) {
    case 1:
        i = 9;
        table = (int)gFlightObjects;
        base = 0x3BD08;
        do {
            value = i << 2;
            value += table;
            temp = *(int *)value;
            value = *(int *)(temp + 36);
            i++;
            if (value < 17 || *(int *)(temp + 68) <= 0) continue;
            value = *(int *)(temp + 72);
            value >>= 12;
            value += base;
            a = value;
            if (value < 0) a = -a;
            value = *(int *)(temp + 80);
            value >>= 12;
            value += base;
            b = value;
            if (value < 0) b = -b;
            temp = a + b;
            value = 0xAFFF;
            if (temp <= value) {
                a *= a;
                __asm__("nop\n\tnop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
                value = b * b;
                __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
                if (gsLengthRoot(a + value) < 8192) return 1;
            }
        } while (i < 12);
        return 0;
    case 7:
        i = 0;
        a = 1;
search:
        value = (i << 1) + i;
        value = (value << 2) + i;
        value = (value << 3) - i;
        temp = value << 2;
        value = *(int *)((int)gObjects + temp);
        if (value == a && *(int *)((int)gObjects + temp + 60)) goto found; /* FAKE(goto): preserve the shared control path */
        if (++i < 63) goto search; /* FAKE(goto): preserve the shared control path */
found:
        value = (i << 1) + i;
        value = (value << 2) + i;
        value = (value << 3) - i;
        value <<= 2;
        if (*(int *)((int)gObjects + value + 68) <= 0) break;
        value = 0x36000000;
        temp = gRangeOriginZ;
        if (value >= temp) return 0;
        __asm__("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
        value = 1;
        return value;
    case 10:
        temp = gSecondFlightObject;
        if (*(int *)temp) return 1;
        if (*(int *)(temp + 68) > 0) return 0;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        return 1;
    case 12:
        i = 8;
        base = (int)gFlightObjects;
        do {
            value = i << 2;
            value += base;
            temp = *(int *)value;
            value = *(int *)(temp + 36);
            i++;
            if (value < 17 || *(int *)(temp + 68) <= 0) continue;
            value = *(int *)(temp + 72);
            value >>= 12;
            value += 14337;
            a = value;
            if (value < 0) a = -a;
            value = *(int *)(temp + 80);
            value >>= 12;
            value += -19459;
            b = value;
            if (value < 0) b = -b;
            temp = a + b;
            value = 0xAFFF;
            if (temp <= value) {
                a *= a;
                __asm__("nop\n\tnop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
                value = b * b;
                __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
                if (gsLengthRoot(a + value) < 8192) return 1;
            }
        } while (i < 13);
    }
    return 0;
}
