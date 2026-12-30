extern int gCampaignStage, gSecondFlightObject, gRangeOriginZ;
extern int gObjects[], gFlightObjects[];
extern int gsLengthRoot(int);

int checkMissionCompletion(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");

    temp = gCampaignStage;
    __asm__("" : : "r"(temp) : "$2"); /* FAKE(asm): preserve load and argument order */
    switch (temp) {
    case 10:
        temp = gSecondFlightObject;
        if (!*(int *)temp && *(int *)(temp + 68) > 0) {
            value = *(int *)(temp + 72);
            a = value >> 12;
            value = *(int *)(temp + 80);
            if (a < 0) a = -a;
            __asm__("" : : "r"(a) : "$5"); /* FAKE(asm): preserve load and argument order */
            b = value >> 12;
            value = -180000;
            b += value;
            if (b < 0) b = -b;
            __asm__("" : : "r"(b) : "$2"); /* FAKE(asm): preserve load and argument order */
            temp = a + b;
            value = 0xAFFF;
            if (temp <= value) {
                a *= a;
                __asm__("nop\n\tnop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
                value = b * b;
                __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
                if (gsLengthRoot(a + value) < 8192) return 1;
            }
        }
        temp = 0;
        b = 1;
        do {
            value = (temp << 1) + temp;
            value = (value << 2) + temp;
            value = (value << 3) - temp;
            a = value << 2;
            value = *(int *)((int)gObjects + a);
            if (value == b && *(int *)((int)gObjects + a + 60)) temp = 10000;
        } while (++temp < 63);
        value = temp < 100;
        break;
    case 18:
        value = 0x3ab00000;
        temp = gRangeOriginZ;
        value = value < temp;
        break;
    default:
        temp = 0;
        b = 1;
        do {
            value = (temp << 1) + temp;
            value = (value << 2) + temp;
            value = (value << 3) - temp;
            a = value << 2;
            value = *(int *)((int)gObjects + a);
            if (value == b && *(int *)((int)gObjects + a + 60)) temp = 10000;
        } while (++temp < 63);
        value = temp < 100;
    }
    if (!value) return 0;
    __asm__("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
    return 1;
}
