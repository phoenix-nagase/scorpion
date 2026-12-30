extern int gFlightRule, gGridModelFlags[], gTerrainSubtiles, gTerrainSamples;
extern int firstFlag __asm__("gGridModelFlags"); /* FAKE(asm): keep the initial flag reference independent */

void initGridModelFlags(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int k __asm__("$4");
    register int j __asm__("$5");
    register int i __asm__("$6");
    register int min __asm__("$7");
    register int base __asm__("$8");
    register int table __asm__("$9");
    register int samples __asm__("$10");
    register int tiles __asm__("$11");
    register int flags __asm__("$12");
    volatile int pad[2]; /* FAKE(pad): retain the original frame */

    value = gFlightRule;
    firstFlag = 0;
    if (value) {
        i = 0;
        k = (int)(gGridModelFlags + 1);
        temp = 1;
        __asm__("" : "=r"(k) : "0"(k)); /* FAKE(asm): preserve load and argument order */
        do {
            value = i << 2;
            value += k;
            *(int *)value = temp;
        } while (++i < 128);
        return;
    }
    value = gTerrainSubtiles;
    i = 0;
    if (!*(int *)value) return;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    flags = (int)(gGridModelFlags + 1);
    tiles = gTerrainSubtiles;
    samples = gTerrainSamples;
    __asm__("" : "=r"(flags), "=r"(tiles), "=r"(samples) : "0"(flags), "1"(tiles), "2"(samples)); /* FAKE(asm): preserve load and argument order */
    do {
        min = 0;
        j = 0;
        value = i << 2;
        value += tiles;
        table = *(int *)(value + 4);
        do {
            value = j << 1;
            value += table;
            value = *(short *)value;
            k = 0;
            base = value << 4;
            do {
                value = base + k;
                value <<= 1;
                value += samples;
                temp = *(short *)value;
                if (temp < min) min = temp;
            } while (++k < 16);
        } while (++j < 64);
        value = min < -139;
        if (!value) {
            value = i << 2;
            value += flags;
            *(int *)value = 0;
        } else {
            value = i << 2;
            value += flags;
            *(int *)value = 1;
        }
        __asm__("" : : "r"(min)); /* FAKE(asm): preserve load and argument order */
    } while ((unsigned)++i < *(unsigned *)tiles);
}
