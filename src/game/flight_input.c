#include "types.h"

extern int gFlightButtons, gPressedButtons;
extern u16 gSecondFlightButtons, gSecondPressedButtons;
extern int gViewButton, gCueDisabled, gControllerBindings[];
extern int gGunButton, gMissileButton, gUseNegcon;
extern int gTwistCenter, gTwistUpperRange, gTwistLowerRange;
extern int gThrottleInput[], gBrakeInput[], gRollInput[], gPitchInput[], gYawInput[];
extern u8 gPadAxes[], gPlayerFlights[];
extern void toggleViewTarget(void *), startGunBurst(void *), launchMissile(void *);
extern int setPitchInputMin(void *);
extern int setPitchInputMax(void *);
extern int setRollInputMin(void *);
extern int setRollInputMax(void *);
extern int setYawInputMin(void *);
extern int setYawInputMax(void *);
extern int applyDigitalBrake(void *);
extern int applyDigitalThrottle(void *);

#define FIELD(array) (*(int *)((int)(array) + value))

int readPlayerFlightInput(int player) {
    /* FAKE(asm): preserve the original register allocation */
    register int slot __asm__("$16") = player;
    register int held __asm__("$17");
    register int pressed __asm__("$18");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int twist __asm__("$6");

    __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
    if (slot) {
        held = gSecondFlightButtons;
        pressed = gSecondPressedButtons;
    } else {
        held = gFlightButtons;
        pressed = gPressedButtons;
    }
    value = gViewButton;
    if (pressed & value) {
        a = slot * 3;
        value = a << 3;
        a += value;
        a <<= 4;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        toggleViewTarget((void *)(a + value));
    }
    if (gCueDisabled == 1) return 0;
    value = gControllerBindings[0];
    if (held & value) {
        a = slot * 3;
        value = a << 3;
        a += value;
        a <<= 4;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        setPitchInputMin((void *)(a + value));
    }
    value = gControllerBindings[1];
    if (held & value) {
        a = slot * 3;
        value = a << 3;
        a += value;
        a <<= 4;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        setPitchInputMax((void *)(a + value));
    }
    value = gControllerBindings[2];
    if (held & value) {
        a = slot * 3;
        value = a << 3;
        a += value;
        a <<= 4;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        setRollInputMin((void *)(a + value));
    }
    value = gControllerBindings[3];
    if (held & value) {
        a = slot * 3;
        value = a << 3;
        a += value;
        a <<= 4;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        setRollInputMax((void *)(a + value));
    }
    value = gControllerBindings[4];
    if (held & value) {
        a = slot * 3;
        value = a << 3;
        a += value;
        a <<= 4;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        setYawInputMin((void *)(a + value));
    }
    value = gControllerBindings[5];
    if (held & value) {
        a = slot * 3;
        value = a << 3;
        a += value;
        a <<= 4;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        setYawInputMax((void *)(a + value));
    }
    value = gGunButton;
    if (held & value) {
        a = slot * 3;
        value = a << 3;
        a += value;
        a <<= 4;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        startGunBurst((void *)(a + value));
    }
    value = gMissileButton;
    if (pressed & value) {
        a = slot * 3;
        value = a << 3;
        a += value;
        a <<= 4;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        launchMissile((void *)(a + value));
    }
    if (gUseNegcon) {
        value = (int)gPadAxes;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        a = ((u8 *)value)[1];
        twist = ((u8 *)value)[0];
        b = ((u8 *)value)[2];
        if (a < 16) a = 0;
        else if (a > 192) a = 192;
        if (b < 16) b = 0;
        else if (b > 192) b = 192;
        value = a * 43;
        temp = value << 7;
        a = temp - value;
        if (a < 0) a += 4095;
        value = b * 43;
        temp = value << 7;
        b = temp - value;
        a >>= 12;
        if (b < 0) b += 4095;
        value = slot * 3;
        temp = value << 3;
        value += temp;
        temp = gTwistCenter;
        b >>= 12;
        value <<= 4;
        FIELD(gThrottleInput) = a;
        FIELD(gBrakeInput) = b;
        value = twist - temp;
        if (__builtin_abs(value) < 8) {
            twist = temp;
        } else {
            temp = gTwistCenter;
            if (temp < twist) {
                value = twist - temp;
                a = gTwistUpperRange;
                if (a < value) twist = a + temp;
                value = gTwistUpperRange;
                temp = 0x80000;
                temp /= value;
                value = gTwistCenter;
                value = twist - value;
                twist = temp * value;
                __asm__("nop\n\tnop" : "=r"(twist) : "0"(twist)); /* FAKE(asm): retain padding after mflo */
                if (twist < 0) twist += 4095;
                value = gTwistCenter;
                twist >>= 12;
                twist += value;
            } else {
                a = gTwistCenter;
                temp = gTwistLowerRange;
                value = a - twist;
                if (temp < value) twist = a - temp;
                value = gTwistLowerRange;
                temp = 0x80000;
                temp /= value;
                value = gTwistCenter;
                value -= twist;
                temp *= value;
                __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
                if (temp < 0) temp += 4095;
                value = gTwistCenter;
                temp >>= 12;
                twist = value - temp;
            }
        }
        value = gTwistCenter;
        twist += 128;
        temp = gControllerBindings[13];
        twist -= value;
        if (temp == 1) goto pitch; /* FAKE(goto): preserve the shared control path */
        if (temp == 0) goto roll; /* FAKE(goto): preserve the shared control path */
        if (temp == 2) goto yaw; /* FAKE(goto): preserve the shared control path */
        return 0;
roll:
        value = slot * 3;
        temp = value << 3;
        value += temp;
        value <<= 4;
        FIELD(gRollInput) = twist;
        return 0;
pitch:
        value = slot * 3;
        temp = value << 3;
        value += temp;
        value <<= 4;
        FIELD(gPitchInput) = twist;
        return 0;
yaw:
        value = slot * 3;
        temp = value << 3;
        value += temp;
        value <<= 4;
        FIELD(gYawInput) = twist;
        return 0;

    } else {
        value = gControllerBindings[6];
        if (held & value) {
            a = slot * 3;
            value = a << 3;
            a += value;
            a <<= 4;
            value = (int)gPlayerFlights;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            applyDigitalBrake((void *)(a + value));
        }
        value = gControllerBindings[7];
        if (held & value) {
            a = slot * 3;
            value = a << 3;
            a += value;
            a <<= 4;
            value = (int)gPlayerFlights;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            applyDigitalThrottle((void *)(a + value));
        }
    }
    return 0;
}
