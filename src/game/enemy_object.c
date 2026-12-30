extern int *gFlightObjects[];
extern int opponentDistance(int *, int *), checkMissileHit(int *), getTerrainHeight(int *);
extern void computeVelocity(int *), queuePositionedSound(int *, int), updateViewSound(int);
extern void getAimAngles(int *, int *, int *), updateFlightAngles(int *, int *);
extern void createObjectTrail(int *), createFlash(int *), releaseLinkedObject(int *);

#define F(off) p[(off) / 4]

void updateEnemyObject(int *object) {
    /* FAKE(asm): preserve the original register allocation */
    register int range __asm__("$16");
    register int *p __asm__("$17") = object;
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    int pos[4], aim[2];

    temp = F(0x10c);
    switch (temp) {
    case 0:
        F(40) = 257;
        F(140) = F(92);
        F(144) = F(96);
        value = F(100);
        range = (int)(p + 18);
        a = range;
        __asm__("" : : "r"(a)); /* FAKE(asm): preserve load and argument order */
        F(148) = value;
        computeVelocity((int *)a);
        F(156) = F(72);
        F(160) = F(76);
        value = F(80);
        F(68) = 0;
        F(164) = value;
        value = F(268);
        a = range;
        b = 7;
        __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
        F(268) = value + 1;
        F(312) = 5;
        queuePositionedSound((int *)a, b);
        value = F(24);
        if (value >= 0 && opponentDistance(p, gFlightObjects[value]) < 4608) value = 3072;
        else value = 8192;
        F(276) = value;
        if (!F(24)) updateViewSound(2);
        /* fall through */
    case 1:
        temp = F(312);
        F(312) = temp - 1;
        value = (unsigned)temp >> 31;
        value = temp + value;
        value >>= 1;
        value <<= 1;
        if (temp == value) createFlash(p + 18);
        F(72) += F(124);
        F(76) += F(128);
        F(80) += F(132);
        value = F(24);
        if (value >= 0) {
            temp = (int)gFlightObjects[value];
            value = F(8);
            *(int *)(temp + 16) = value;
        }
        value = F(88);
        temp = 0x11c000;
        value += 0x3000;
        F(88) = value;
        if (value > temp) F(88) = temp;
        if (F(312)) break;
        value = F(268);
        F(312) = 0;
        F(268) = value + 1;
        F(272) = 0x7ffffff;
        F(280) = 20;
        break;
    case 2:
        value = F(88);
        temp = 0x11c000;
        value += 0x1654;
        F(88) = value;
        if (value > temp) F(88) = temp;
        value = F(24);
        if (value >= 0) {
            temp = (int)gFlightObjects[value];
            value = F(8);
            *(int *)(temp + 16) = value;
            value = F(24);
            F(116) = 0;
            F(112) = 0;
            F(108) = 0;
            F(100) = 0;
            b = (int)gFlightObjects[value];
            a = (int)(p + 18);
            c = (int)aim;
            __asm__("" : : "r"(a), "r"(c)); /* FAKE(asm): preserve load and argument order */
            getAimAngles((int *)a, (int *)(b + 72), (int *)c);
            temp = F(92);
            value = -0x5a000;
            temp += value;
            if ((unsigned)temp <= 0xb3fff) {
                aim[1] = (aim[1] + 2048) & 4095;
                aim[0] = -aim[0];
            }
            temp = aim[1];
            if ((unsigned)(temp - 1025) < 1023) {
                value = temp - 1024;
                value ^= 2047;
                aim[1] = value - 1024;
            }
            temp = aim[1];
            __asm__("" : : "r"(temp) : "$4"); /* FAKE(asm): preserve load and argument order */
            a = (int)(p + 23);
            if (temp > 2048) {
                value = temp - 4096;
                aim[1] = value;
            }
            temp = aim[0];
            value = aim[1];
            range = temp;
            if (temp < 0) range = -range;
            if (value < 0) value = -value;
            range += value;
            value = F(276);
            temp *= value;
            __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
            F(108) = temp / range;
            value = aim[1];
            temp = F(276);
            value *= temp;
            __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
            value /= range;
            __asm__("" : : "r"(value) : "$5"); /* FAKE(asm): preserve load and argument order */
            b = (int)(p + 27);
            __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
            F(112) = value;
            updateFlightAngles((int *)a, (int *)b);
            b = F(92);
            temp = -0x5a000;
            value = 0xb3fff;
            temp = b + temp;
            if ((unsigned)temp <= (unsigned)value) {
                a = 360;
                __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
                temp = b / a;
                value = 2048;
                value -= temp;
                value &= 4095;
                temp = (value << 1) + value;
                value = (temp << 4) - temp;
                F(92) = value << 3;
                value = F(96);
                value /= a;
                value -= 2048;
                value &= 4095;
                temp = (value << 1) + value;
                value = (temp << 4) - temp;
                F(96) = value << 3;
            }
            F(140) = F(92);
            F(144) = F(96);
            F(148) = F(100);
        }
        computeVelocity(p + 18);
        F(72) += F(124);
        F(76) += F(128);
        F(80) += F(132);
        value = F(12);
        value = (int)gFlightObjects[value];
        temp = *(int *)(value + 72);
        value = F(72);
        temp -= value;
        if (temp < 0) temp += 4095;
        temp >>= 12;
        pos[0] = temp;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = F(12);
        value = (int)gFlightObjects[value];
        temp = *(int *)(value + 76);
        value = F(76);
        temp -= value;
        if (temp < 0) temp += 4095;
        temp >>= 12;
        pos[1] = temp;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = F(12);
        value = (int)gFlightObjects[value];
        temp = *(int *)(value + 80);
        value = F(80);
        temp -= value;
        if (temp < 0) temp += 4095;
        value = pos[0];
        range = value * value;
        __asm__("nop" : "=r"(range) : "0"(range)); /* FAKE(asm): retain padding after mflo */
        value = pos[1];
        value *= value;
        __asm__("nop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        temp >>= 12;
        range += value;
        value = temp * temp;
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        range += value;
        pos[2] = temp;
        if (range > 0x6400000) {
            F(268) = 3;
            if (!F(12)) updateViewSound(23);
        } else if (checkMissileHit(p) >= 0) {
            createObjectTrail(p);
            F(268) = 3;
        } else {
            value = getTerrainHeight(p + 18);
            __asm__("" : "=r"(p) : "0"(p)); /* FAKE(asm): preserve load and argument order */
            temp = F(76);
            value <<= 12;
            temp = temp < value;
            if (!temp) {
                a = (int)p;
                value = F(124);
                temp = (value << 2) + value;
                value = F(72);
                F(72) = value - temp;
                value = F(128);
                temp = (value << 2) + value;
                value = F(76);
                F(76) = value - temp;
                value = F(132);
                temp = (value << 2) + value;
                value = F(80);
                F(80) = value - temp;
                createObjectTrail((int *)a);
                queuePositionedSound(p + 18, 26);
                F(268) = 3;
            } else {
                temp = F(312);
                F(312) = temp - 1;
                value = (unsigned)temp >> 31;
                value = temp + value;
                value >>= 1;
                value <<= 1;
                if (temp == value) createFlash(p + 18);
            }
        }
        value = F(24);
        if (value >= 0) {
            value = (int)gFlightObjects[value];
            temp = *(int *)(value + 72);
            value = F(72);
            temp -= value;
            if (temp < 0) temp += 4095;
            temp >>= 12;
            pos[0] = temp;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = F(24);
            value = (int)gFlightObjects[value];
            temp = *(int *)(value + 76);
            value = F(76);
            temp -= value;
            if (temp < 0) temp += 4095;
            temp >>= 12;
            pos[1] = temp;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = F(24);
            value = (int)gFlightObjects[value];
            temp = *(int *)(value + 80);
            value = F(80);
            temp -= value;
            if (temp < 0) temp += 4095;
            value = pos[0];
            range = value * value;
            __asm__("nop" : "=r"(range) : "0"(range)); /* FAKE(asm): retain padding after mflo */
            value = pos[1];
            value *= value;
            __asm__("nop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
            temp >>= 12;
            range += value;
            value = temp * temp;
            __asm__("nop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
            pos[2] = temp;
            range += value;
            if (F(272) < range && !--F(280)) {
                F(268) = 3;
                if (!F(12)) updateViewSound(23);
            }
            F(272) = range;
        }
        F(156) = F(72);
        F(160) = F(76);
        F(164) = F(80);
        break;
    case 3:
        value = F(24);
        if (value >= 0) gFlightObjects[value][7] = 0;
        releaseLinkedObject(p);
        break;
    }
}
