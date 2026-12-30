#include "types.h"

typedef struct {
    u8 pad00[0x6C];
    int dx, dy, dz;
    u8 pad78[0xB8];
    int speed, maxSpeed, cruise, minSpeed, amplitude, thrust, brake;
    int roll, rollInput, pitch, pitchInput, yaw, yawInput;
    int nextRate;
    int rollMax, rollStep, rollReturn;
    int pitchMax, pitchStep, pitchReturn;
    int yawMax, yawStep, yawReturn;
    u8 padState[0x10];
    int boostState, boost;
} StickMotion;

extern int gSpeedStep;
extern int gFlightRule;
extern short gAccelerationRates[], gCoastRates[], gBrakeRates[];

void updateAlternateSpeed(StickMotion *src) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int target __asm__("$4");
    register StickMotion *obj __asm__("$5");
    register int brake __asm__("$6");
    value = gFlightRule;
    obj = src;
    if (value) {
        value = obj->cruise;
        temp = obj->speed;
        if (temp < value) {
            value = temp + 0x10000;
            temp = obj->cruise;
            obj->speed = value;
            if (value > temp) obj->speed = temp;
        } else {
            value = obj->speed - 0x10000;
            temp = obj->cruise;
            obj->speed = value;
            if (value < temp) obj->speed = temp;
        }
    } else {
        brake = obj->thrust;
        target = obj->speed;
        if (brake) {
            value = gAccelerationRates[target / gSpeedStep];
            value *= brake;
            __asm__("nop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
            temp = obj->maxSpeed;
            value += target;
            obj->speed = value;
            if (value > temp) obj->speed = temp;
        } else {
            brake = obj->brake;
            if (brake) {
                temp = obj->speed;
                value = gBrakeRates[temp / gSpeedStep];
                value *= brake;
                __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
                temp -= value;
                value = obj->minSpeed;
                obj->speed = temp;
                if (temp < value) obj->speed = value;
            } else {
                value = obj->cruise;
                target = obj->speed;
                if (target < value) {
                    value = gCoastRates[target / gSpeedStep];
                    temp = obj->cruise;
                    value = (value << 8) + target;
                    obj->speed = value;
                    if (value > temp) obj->speed = temp;
                } else {
                    temp = obj->speed;
                    value = gCoastRates[temp / gSpeedStep];
                    temp -= value << 8;
                    value = obj->cruise;
                    obj->speed = temp;
                    if (temp < value) obj->speed = value;
                }
            }
        }
    }
}
