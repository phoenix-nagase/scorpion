#include "types.h"

typedef struct {
    u8 pad00[0x1C];
    int command;
    u8 pad20[0x28];
    int x, y, z, field54, speed;
    u8 pad5C[0x10];
    int dx, dy, dz;
    u8 pad78[0x94];
    int state;
    u8 pad110[0xC];
    int phase, timer, field124, height;
    u8 pad12C[0x10];
    int enabled, rate;
    u8 pad144[0x10];
    int offsetX, offsetY, field15C, red, field164, green, field16C, blue;
    u8 pad174[0x44];
    short voice;
    u8 pad1BA[0x20E];
} VersusFlightPlayer;
extern VersusFlightPlayer gPlayerFlights[];
extern int getTerrainHeight(int *);
extern void advancePosition(int *);
extern void setScaledVoiceVolume(int, int, int);
extern void computeVelocity(int *);
extern void updateFlightEffects(VersusFlightPlayer *, int);
extern void updateFlightState0(VersusFlightPlayer *, int);
extern void updateFlightState1(VersusFlightPlayer *, int);
extern void updateFlightState2(VersusFlightPlayer *, int);
extern void updateFlightState3(VersusFlightPlayer *, int);
extern void updateFlightState4(VersusFlightPlayer *, int);
extern void updateFlightState8(VersusFlightPlayer *, int);
extern void updateFlightState9(VersusFlightPlayer *, int);
extern void updateFlightState10(VersusFlightPlayer *, int);

void updatePlayerFlight(int slot) {
    static void *const states[] = {
        &&normal, &&turn, &&hit, &&special, &&extra, &&move,
        &&move, &&move, &&landing, &&ending, &&done
    };
    volatile int frame[6]; /* FAKE(pad): retain stack frame size */
    /* FAKE(asm): preserve the original register allocation */
    register int player __asm__("$18") = slot;
    register VersusFlightPlayer *obj __asm__("$17");
    register int *position __asm__("$16");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int coord __asm__("$4");

    __asm__("" : "=r"(player) : "0"(player)); /* FAKE(asm): preserve load and argument order */
    value = player * sizeof(*obj);
    temp = (int)gPlayerFlights;
    obj = (VersusFlightPlayer *)(value + temp);
    obj->dz = 0;
    obj->dy = 0;
    obj->dx = 0;
    obj->offsetY = 0;
    obj->offsetX = 0;
    obj->blue = obj->green = obj->red = 128;
    value = getTerrainHeight(&obj->x);
    temp = obj->y;
    temp -= value << 12;
    value = obj->timer;
    obj->height = temp;
    if (value <= 0 && obj->state < 8) {
        setScaledVoiceVolume(obj->voice, 0, 0);
        obj->state = 9;
    }
    if (obj->state < 8 && obj->command == 2) {
        obj->state = obj->command;
        obj->phase = 0;
    }
    temp = obj->state;
    value = 10;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)temp > (unsigned)value) goto move; /* FAKE(goto): share the position update */
    value = temp << 2;
    goto **(void **)((char *)states + value); /* FAKE(goto): reproduce the indexed state dispatch */
normal:
    updateFlightState0(obj, player);
    goto move; /* FAKE(goto): share the position update */
turn:
    updateFlightState1(obj, player);
    goto move; /* FAKE(goto): share the position update */
hit:
    updateFlightState2(obj, player);
    goto move; /* FAKE(goto): share the position update */
special:
    updateFlightState3(obj, player);
    goto move; /* FAKE(goto): share the position update */
extra:
    updateFlightState4(obj, player);
    goto move; /* FAKE(goto): share the position update */
landing:
    updateFlightState8(obj, player);
    goto move; /* FAKE(goto): share the position update */
ending:
    updateFlightState9(obj, player);
    goto move; /* FAKE(goto): share the position update */
done:
    updateFlightState10(obj, player);
move:
    position = &obj->x;
    obj->speed = obj->rate / 256;
    computeVelocity(position);
    advancePosition(position);
    coord = obj->x;
    value = 0x7F000000;
    temp = coord;
    if (coord < 0) temp = -temp;
    if (temp > value) {
        if (coord >= 0) {
            value = coord - 0x8000000;
            obj->x = value;
        } else obj->x += 0x8000000;
    }
    coord = obj->z;
    value = 0x7F000000;
    temp = coord;
    if (coord < 0) temp = -temp;
    if (temp > value) {
        if (coord >= 0) {
            value = coord - 0x8000000;
            obj->z = value;
        } else obj->z += 0x8000000;
    }
    if (obj->enabled) updateFlightEffects(obj, player);
    value = obj->phase;
    obj->command = 0;
    obj->phase = value + 1;
}
