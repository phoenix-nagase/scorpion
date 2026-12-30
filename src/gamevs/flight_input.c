#include "types.h"

extern int gFlightButtons, gPressedButtons;
extern u16 gSecondFlightButtons, gSecondPressedButtons;
extern int gFlightControls[], gFlightBindings[], gUseNegcon[];
extern int gTwistCenters[], gTwistUpperRanges[], gTwistLowerRanges[];
extern int gThrottleInput[], gBrakeInput[], gRollInput[], gPitchInput[], gYawInput[];
extern u8 gPadAxes[], gSecondPadAxes[], gPlayerFlights[];
extern void startGunBurst(void *), launchMissile(void *);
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
    register int twist __asm__("$17");
    register int brake __asm__("$18");
    register int throttle __asm__("$19");
    register int held __asm__("$20");
    register int pressed __asm__("$21");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");

    __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
    if (slot) {
        value = (int)gSecondPadAxes;
        held = gSecondFlightButtons;
        pressed = gSecondPressedButtons;
    } else {
        value = (int)gPadAxes;
        held = gFlightButtons;
        pressed = gPressedButtons;
    }
    twist = ((u8 *)value)[0];
    throttle = ((u8 *)value)[1];
    brake = ((u8 *)value)[2];
    value = gFlightControls[slot * 14 + 0];
    __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
    if (held & value) {
        a = slot * 968;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        setPitchInputMin((void *)(a + value));
    }
    value = gFlightControls[slot * 14 + 1];
    __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
    if (held & value) {
        a = slot * 968;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        setPitchInputMax((void *)(a + value));
    }
    value = gFlightControls[slot * 14 + 2];
    __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
    if (held & value) {
        a = slot * 968;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        setRollInputMin((void *)(a + value));
    }
    value = gFlightControls[slot * 14 + 3];
    __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
    if (held & value) {
        a = slot * 968;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        setRollInputMax((void *)(a + value));
    }
    value = gFlightControls[slot * 14 + 4];
    __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
    if (held & value) {
        a = slot * 968;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        setYawInputMin((void *)(a + value));
    }
    value = gFlightControls[slot * 14 + 5];
    __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
    if (held & value) {
        a = slot * 968;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        setYawInputMax((void *)(a + value));
    }
    value = gFlightBindings[slot * 14];
    __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
    if (held & value) {
        a = slot * 968;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        startGunBurst((void *)(a + value));
    }
    value = gFlightBindings[slot * 14 + 1];
    __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
    if (pressed & value) {
        a = slot * 968;
        value = (int)gPlayerFlights;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        launchMissile((void *)(a + value));
    }
    value = slot * 968;
    if (FIELD(gUseNegcon)) {
        if (throttle < 16) throttle = 0;
        else if (throttle > 192) throttle = 192;
        if (brake < 16) brake = 0;
        else if (brake > 192) brake = 192;
        value = throttle * 43;
        temp = value << 7;
        throttle = temp - value;
        if (throttle < 0) throttle += 4095;
        value = brake * 43;
        temp = value << 7;
        brake = temp - value;
        throttle >>= 12;
        if (brake < 0) brake += 4095;
        brake >>= 12;
        value = slot * 968;
        FIELD(gThrottleInput) = throttle;
        FIELD(gBrakeInput) = brake;
        __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
        temp = gTwistCenters[slot];
        value = twist - temp;
        if (__builtin_abs(value) < 8) {
            twist = temp;
        } else {
            a = slot << 2;
            temp = *(int *)((int)gTwistCenters + a);
            if (temp < twist) {
                value = twist - temp;
                a = *(int *)((int)gTwistUpperRanges + a);
                if (a < value) twist = a + temp;
                a = slot << 2;
                value = *(int *)((int)gTwistUpperRanges + a);
                temp = 0x80000;
                temp /= value;
                value = *(int *)((int)gTwistCenters + a);
                value = twist - value;
                twist = temp * value;
                __asm__("nop\n\tnop" : "=r"(twist) : "0"(twist)); /* FAKE(asm): retain padding after mflo */
                if (twist < 0) twist += 4095;
                value = gTwistCenters[slot];
                twist >>= 12;
                twist += value;
            } else {
                temp = slot << 2;
                a = *(int *)((int)gTwistCenters + temp);
                temp = *(int *)((int)gTwistLowerRanges + temp);
                value = a - twist;
                if (temp < value) twist = a - temp;
                value = (int)gTwistCenters;
                __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
                a = slot << 2;
                b = a + value;
                __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
                value = *(int *)((int)gTwistLowerRanges + a);
                temp = 0x80000;
                temp /= value;
                value = *(int *)b;
                value -= twist;
                temp *= value;
                __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
                if (temp < 0) temp += 4095;
                value = *(int *)b;
                temp >>= 12;
                twist = value - temp;
            }
        }
        value = gTwistCenters[slot];
        twist += 128;
        twist -= value;
        __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
        value = slot * 56;
        temp = *(int *)((int)gFlightControls + value + 52);
        if (temp == 1) goto pitch; /* FAKE(goto): preserve the shared control path */
        if (temp == 0) goto roll; /* FAKE(goto): preserve the shared control path */
        if (temp == 2) goto yaw; /* FAKE(goto): preserve the shared control path */
        return 0;
roll:
        value = slot * 968;
        FIELD(gRollInput) = twist;
        return 0;
pitch:
        value = slot * 968;
        FIELD(gPitchInput) = twist;
        return 0;
yaw:
        value = slot * 968;
        FIELD(gYawInput) = twist;
        return 0;

    } else {
        value = gFlightControls[slot * 14 + 6];
        __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
        if (held & value) {
            a = slot * 968;
            value = (int)gPlayerFlights;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            applyDigitalBrake((void *)(a + value));
        }
        value = gFlightControls[slot * 14 + 7];
        __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
        if (held & value) {
            a = slot * 968;
            value = (int)gPlayerFlights;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            applyDigitalThrottle((void *)(a + value));
        }
    }
    return 0;
}
