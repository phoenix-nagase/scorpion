#include "types.h"

typedef struct {
    int type, distance;
    u8 pad08[0x1C];
    int model, index, link, active;
    u8 pad34[0x14];
    int x, y, z;
    u8 pad54[0xA8];
    int draw;
} ModelObject;

extern int gsLengthRoot(int);
extern void GsLinkObject4(void *, void *, int);
extern int gMissionModels;
extern int gTerrainView[];

int linkMissileModel(ModelObject *source) {
    /* FAKE(asm): preserve the original register allocation */
    register ModelObject *obj __asm__("$16") = source;
    register int x __asm__("$7");
    register int y __asm__("$6");
    register int z __asm__("$5");
    register int sum __asm__("$4");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int *view __asm__("$4");
    register int arg __asm__("$5");

    view = gTerrainView;
    __asm__("" : "=r"(view) : "0"(view)); /* FAKE(asm): preserve load and argument order */
    temp = obj->x;
    value = view[0];
    x = temp - value;
    temp = obj->y;
    value = view[1];
    y = temp - value;
    temp = obj->z;
    value = view[2];
    x >>= 13;
    y >>= 13;
    z = temp - value;
    z >>= 13;
    temp = __builtin_abs(x);
    value = __builtin_abs(y);
    temp += value;
    value = __builtin_abs(z);
    temp += value;
    value = 0xAFFF;
    if (temp > value) return 0;
    sum = x * x;
    __asm__("nop\n\tnop" : "=r"(sum) : "0"(sum)); /* FAKE(asm): retain padding after mflo */
    value = y * y;
    __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
    sum += value;
    value = z * z;
    __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
    value = gsLengthRoot(sum + value);
    if (value >= 0x4000) return 0;
    value = obj->index;
    temp = gMissionModels;
    value = *(int *)((value << 2) + temp);
    sum = value + 12;
    value = obj->link;
    arg = (int)&obj->draw;
    if (value != sum) {
        obj->link = sum;
        GsLinkObject4((void *)sum, (void *)arg, 0);
    }
    return 1;
}
