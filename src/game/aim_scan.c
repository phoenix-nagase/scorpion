#include "types.h"

typedef struct {
    u8 pad0[0x18];
    int side, field1C, field20, model, field28, field2C, active;
    u8 pad34[0x10];
    int health, x, y, z;
} ScanTarget;
extern ScanTarget *gFlightObjects[];
extern void getAimAngles(int *, int *, int *);

int scanAimTargets(void) {
    int angles[2];
    /* FAKE(asm): preserve the original register allocation */
    register int count __asm__("$17") = 0;
    register int i __asm__("$16");
    register ScanTarget **list __asm__("$18");
    register ScanTarget *obj __asm__("$5");
    register int *point __asm__("$5");
    register int *origin __asm__("$4");
    register int *result __asm__("$6");
    register int value __asm__("$2");

    i = 1;
    list = gFlightObjects;
    __asm__("" : "=r"(list) : "0"(list)); /* FAKE(asm): preserve load and argument order */
    do {
        obj = list[i];
        if (obj->active && obj->health > 0 && obj->model < 32 && !obj->side) {
            point = &obj->x;
            origin = (int *)gFlightObjects[0];
            result = angles;
            __asm__("" : "=r"(result) : "0"(result)); /* FAKE(asm): preserve load and argument order */
            getAimAngles(origin + 18, point, result);
            value = __builtin_abs(angles[0]);
            if (value < 303) {
                value = __builtin_abs(angles[1]);
                if (value >= 1536) return 1;
            }
            if (++count == 2) return 0;
        }
    } while (++i < 64);
    return 0;
}
