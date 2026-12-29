#include "types.h"

typedef struct ManeuverObject ManeuverObject;
typedef int (*ManeuverCallback)();
struct ManeuverObject {
    u8 pad00[0x158];
    int duration, field15C, mode, arg1, arg2, arg3;
    ManeuverCallback maneuver, actions[9];
};
extern int gMissionError;
extern void setMissionActions(ManeuverObject *, int);

void setMissionParameters(ManeuverObject *obj, int mode, int a, int raw, int c) {
    /* FAKE(asm): preserve the original register allocation */
    register int b __asm__("$18");
    static void *const states[] = {
        &&plain, &&plain, &&scaled, &&single, &&single, &&single, &&triple, &&pair, &&plain
    };
    register int index __asm__("$2") = 8; /* FAKE(asm): keep switch index in v0 */
    __asm__("" : "=r"(index) : "0"(index)); /* FAKE(asm): preserve load and argument order */
    b = raw;
    if ((unsigned)mode > (unsigned)index) goto fallback; /* FAKE(goto): retain shared dispatch tails */
    index = mode << 2;
    goto **(void **)((char *)states + index); /* FAKE(goto): reproduce the indexed state dispatch */
plain:
    setMissionActions(obj, mode);
    return;
scaled:
    setMissionActions(obj, mode);
    obj->arg1 = a << 12;
    index = b << 12;
    obj->arg2 = index;
    obj->arg3 = c << 12;
    return;
single:
    setMissionActions(obj, mode);
    obj->arg1 = a;
    return;
triple:
    setMissionActions(obj, mode);
    obj->arg1 = a;
    index = b << 12;
    obj->arg2 = index;
    obj->arg3 = c << 12;
    return;
pair:
    setMissionActions(obj, mode);
    obj->arg1 = a;
    obj->arg2 = b;
    return;
fallback:
    setMissionActions(obj, 0);
    gMissionError = 0x102;
}
