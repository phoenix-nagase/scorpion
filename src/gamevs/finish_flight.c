#include "types.h"

typedef struct {
    u8 pad00[0x128];
    int height;
    u8 pad12C[20];
    int rate;
    u8 pad144[32];
    int pitch;
    u8 pad168[80];
    short engine, wind;
} VsVoiceFlight;

extern short gFlightSoundBank;
extern void setVoicePitch(int, int, int, int, int, int, int);
extern void setScaledVoiceVolume(int, int, int);

void finishPlayerFlight(VsVoiceFlight *src) {
    /* FAKE(asm): preserve the original register allocation */
    register VsVoiceFlight *obj __asm__("$16") = src;
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");

    __asm__("" : "=r"(obj) : "0"(obj)); /* FAKE(asm): preserve load and argument order */
    /* GCC 2.6.3 fills the stack arguments while loading the bank into a1. */
    a = obj->engine;
    setVoicePitch(a, b, 0, 36, 106, ({
        temp = obj->rate;
        b = gFlightSoundBank;
        if (temp < 0) temp += 0xFFFFFF;
        temp >>= 24;
        value = temp + 30;
    }), ({
        temp = obj->rate;
        if (temp < 0) temp += 0x1FFFF;
        temp >>= 17;
        value = temp & 127;
    }));
    a = obj->wind;
    setVoicePitch(a, b, 0, 40, 106, ({
        value = obj->pitch;
        b = gFlightSoundBank;
        value = __builtin_abs(value);
        if (value < 0) value += 1023;
        value = (value >> 10) + 40;
    }), ({
        value = obj->pitch;
        if (value < 0) value += 7;
        value = __builtin_abs(value >> 3) & 127;
    }));
    b = obj->height;
    if (b > -0x400000) {
        c = b;
        if (c < 0) c += 0xFFFF;
        c >>= 16;
        a = obj->wind;
        c += 96;
        setScaledVoiceVolume(a, c, c);
        __asm__(""); /* FAKE(asm): preserve load and argument order */
    } else {
        setScaledVoiceVolume(obj->wind, 32, 32);
    }
}
