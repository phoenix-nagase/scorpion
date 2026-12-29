#include "types.h"

typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
extern Matrix gDropMatrix;
extern void SetTransMatrix(Matrix *);
extern int lookupSinQ12(int);
extern int lookupCosQ12(int);

void updateFlightAngles(int *angles, int *motion) {
    volatile int d[3]; /* FAKE(pad): keep scaled components on the stack */
    /* FAKE(asm): preserve the original register allocation */
    register int check __asm__("$16");
    register int *a __asm__("$17") = angles;
    register int scale __asm__("$18");
    register int *m __asm__("$19");
    register int sinRoll __asm__("$20");
    register int cosPitch __asm__("$21");
    register int sinPitch __asm__("$22");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int part __asm__("$4");
    register int cosRoll __asm__("$5");
    register int sum __asm__("$6");

    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    m = motion;
    SetTransMatrix(&gDropMatrix);
    part = a[0];
    scale = 360;
    __asm__("" : "=r"(scale) : "0"(scale)); /* FAKE(asm): preserve load and argument order */
    value = lookupSinQ12(part / scale);
    part = a[0];
    sinPitch = value;
    value = lookupCosQ12(part / scale);
    part = a[2];
    check = value;
    __asm__("" : "=r"(check) : "0"(check)); /* FAKE(asm): preserve load and argument order */
    part /= scale;
    cosPitch = check;
    value = lookupSinQ12(part);
    part = a[2];
    sinRoll = value;
    part /= scale;
    check <<= 16;
    cosRoll = lookupCosQ12(part);
    /* When pitch is vertical, yaw and roll cannot be separated by cos(pitch). */
    if (!check) {
        if (a[0] / scale > 2048) a[1] += m[2];
        else a[1] -= m[2];
        temp = m[0];
        value = cosRoll << 16;
        value >>= 16;
        part = value * temp;
        __asm__("nop\n\tnop" : "=r"(part) : "0"(part)); /* FAKE(asm): retain padding after mflo */
        if (part < 0) part += 4095;
        value = sinRoll << 16;
        temp = m[1];
        value >>= 16;
        value *= temp;
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        if (value < 0) value += 4095;
        part >>= 12;
        temp = a[0];
        value = part - (value >> 12);
        a[0] = value + temp;
        temp = m[2];
        value = cosPitch << 16;
        value >>= 16;
        part = value * temp;
        __asm__("nop\n\tnop" : "=r"(part) : "0"(part)); /* FAKE(asm): retain padding after mflo */
        if (part < 0) part += 4095;
        value = sinPitch << 16;
        temp = m[1];
        value >>= 16;
        value *= temp;
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        if (value < 0) value += 4095;
        part >>= 12;
        temp = a[2];
        value = part - (value >> 12);
        a[2] = value + temp;
    } else {
        /* Scale components before the fixed-point products. */
        d[0] = m[0] / 64;
        d[1] = m[1] / 64;
        temp = m[2];
        if (temp < 0) temp += 63;
        value = cosRoll << 16;
        d[2] = temp >> 6;
        temp = d[0];
        value >>= 16;
        part = value * temp;
        __asm__("nop\n\tnop" : "=r"(part) : "0"(part)); /* FAKE(asm): retain padding after mflo */
        if (part < 0) part += 4095;
        value = sinRoll << 16;
        temp = d[1];
        value >>= 16;
        value *= temp;
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        if (value < 0) value += 4095;
        part >>= 12;
        value >>= 12;
        temp = a[0];
        value = (part - value) << 6;
        a[0] = value + temp;
        temp = d[0];
        value = (short)sinRoll;
        value *= temp;
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        value /= 4096;
        temp = value << 12;
        value = (short)cosPitch;
        part = temp / value;
        temp = d[1];
        value = (short)cosRoll;
        value *= temp;
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        value /= 4096;
        temp = value << 12;
        value = (short)cosPitch;
        temp = temp / value;
        value = a[1];
        temp = (part + temp) << 6;
        temp += value;
        a[1] = temp;
        temp = d[0];
        value = (short)sinRoll;
        part = value * temp;
        __asm__("nop\n\tnop" : "=r"(part) : "0"(part)); /* FAKE(asm): retain padding after mflo */
        if (part < 0) part += 4095;
        value = sinPitch << 16;
        value >>= 4;
        temp = (short)cosPitch;
        value /= temp;
        part >>= 12;
        temp = part * value;
        __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
        if (temp < 0) temp += 4095;
        value = d[2];
        sum = (temp >> 12) + value;
        temp = d[1];
        value = (short)cosRoll;
        part = value * temp;
        __asm__("nop\n\tnop" : "=r"(part) : "0"(part)); /* FAKE(asm): retain padding after mflo */
        if (part < 0) part += 4095;
        value = sinPitch << 16;
        value >>= 4;
        temp = (short)cosPitch;
        value /= temp;
        part >>= 12;
        value = part * value;
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        value /= 4096;
        temp = a[2];
        value = (sum + value) << 6;
        a[2] = value + temp;
    }
    /* One turn is 4096 angle units at 360 counts per unit. */
    temp = a[0];
    if (temp >= 0x168000) {
        value = 0x168000;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        temp %= value;
        a[0] = temp;
    }
    temp = a[0];
    if (temp < 0) {
        value = 0x168000;
        value = temp + value;
        a[0] = value;
    }
    temp = a[1];
    if (temp >= 0x168000) {
        value = 0x168000;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        temp %= value;
        a[1] = temp;
    }
    temp = a[1];
    if (temp < 0) {
        value = 0x168000;
        value = temp + value;
        a[1] = value;
    }
    temp = a[2];
    if (temp >= 0x168000) {
        value = 0x168000;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        temp %= value;
        a[2] = temp;
    }
    temp = a[2];
    if (temp < 0) {
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        value = 0x168000;
        value = temp + value;
        a[2] = value;
    }
}
