#include "types.h"

typedef struct ManeuverObject ManeuverObject;
typedef int (*ManeuverCallback)();
struct ManeuverObject {
    u8 pad00[0x158];
    int duration, field15C, mode, arg1, arg2, arg3;
    ManeuverCallback maneuver, actions[9];
};
extern int finishManeuver(void);
extern int doManeuverThree(ManeuverObject *);
extern int doManeuverFour(ManeuverObject *);
extern int doManeuverOne(ManeuverObject *);
extern int doManeuverTwo(ManeuverObject *);
extern int doTimedManeuver(ManeuverObject *);

void selectManeuver(ManeuverObject *obj, int mode) {
    ManeuverCallback action;
    static void *const states[] = {
        &&fallback, &&one, &&two, &&three, &&four, &&shortRun, &&longRun
    };
    /* FAKE(asm): preserve the original register allocation */
    register int index __asm__("$2") = 6;
    __asm__("" : "=r"(index) : "0"(index)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)mode > (unsigned)index) goto fallback; /* FAKE(goto): retain shared dispatch tails */
    index = mode << 2;
    goto **(void **)((char *)states + index); /* FAKE(goto): reproduce the indexed state dispatch */
one:
    action = doManeuverOne;
    goto assign; /* FAKE(goto): retain shared dispatch tails */
two:
    action = doManeuverTwo;
    goto assign; /* FAKE(goto): retain shared dispatch tails */
three:
    action = doManeuverThree;
    goto assign; /* FAKE(goto): retain shared dispatch tails */
four:
    action = doManeuverFour;
    goto assign; /* FAKE(goto): retain shared dispatch tails */
shortRun:
    obj->duration = 150;
    action = doTimedManeuver;
    __asm__("" : "=r"(action) : "0"(action)); /* FAKE(asm): preserve load and argument order */
    goto assign; /* FAKE(goto): retain shared dispatch tails */
longRun:
    obj->duration = 280;
    action = doTimedManeuver;
    goto assign; /* FAKE(goto): retain shared dispatch tails */
fallback:
    action = finishManeuver;
assign:
    obj->maneuver = action;
}
