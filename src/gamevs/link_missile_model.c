#include "types.h"

extern int gPlayerModels;
extern void GsLinkObject4(void *, void *, int);

void linkMissileModel(int *source) {
    /* FAKE(asm): preserve the original register allocation */
    register int *obj __asm__("$5") = source;
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int model __asm__("$4");

    __asm__("" : "=r"(obj) : "0"(obj)); /* FAKE(asm): preserve load and argument order */
    value = obj[10];
    temp = gPlayerModels;
    value = *(int *)((value << 2) + temp);
    model = value + 12;
    value = obj[11];
    if (value != model) {
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        obj[11] = model;
        GsLinkObject4((void *)model, obj + 63, 0);
    }
}
