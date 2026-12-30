#include "types.h"

typedef struct {
    u8 pad00[0x140];
    int speed, maxSpeed, cruise, minSpeed, amplitude, thrust, brake;
    u8 pad15C[0x6C];
    short accel[64], coast[64], braking[64];
} VsStickMotion;

extern int gSpeedStep;

void updateAlternateSpeed(VsStickMotion *src) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int target __asm__("$4");
    register VsStickMotion *obj __asm__("$5");
    register int brake __asm__("$6");

    obj = src;
    brake = obj->thrust;
    target = obj->speed;
    if (brake) {
        value = obj->accel[target / gSpeedStep];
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
            value = obj->braking[temp / gSpeedStep];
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
                value = obj->coast[target / gSpeedStep];
                temp = obj->cruise;
                value = (value << 8) + target;
                obj->speed = value;
                if (value > temp) obj->speed = temp;
            } else {
                temp = obj->speed;
                value = obj->coast[temp / gSpeedStep];
                temp -= value << 8;
                value = obj->cruise;
                obj->speed = temp;
                if (temp < value) obj->speed = value;
            }
        }
    }
}
