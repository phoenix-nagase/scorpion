#include "types.h"

typedef struct ManeuverObject ManeuverObject;
typedef int (*ManeuverCallback)();
struct ManeuverObject {
    u8 pad00[0x158];
    int duration, field15C, mode, arg1, arg2, arg3;
    ManeuverCallback maneuver, actions[9];
};
extern int finishManeuver(void);
extern int doMissionActionSeven(ManeuverObject *);
extern int doMissionActionFive(ManeuverObject *);
extern int doMissionActionSix(ManeuverObject *);
extern int doMissionActionThree(ManeuverObject *);
extern int prepareMissionActionTwo(ManeuverObject *);
extern int doMissionActionTwo(ManeuverObject *);
extern int doMissionActionOne(ManeuverObject *);
extern int doMissionActionEight(ManeuverObject *);
extern int trackOpponent(ManeuverObject *);
extern int gMissionError;

void setMissionActions(ManeuverObject *obj, int mode) {
    static void *const states[] = {
        &&track, &&hold, &&special, &&three, &&three, &&five, &&six, &&seven, &&eight
    };
    /* FAKE(asm): preserve the original register allocation */
    register int index __asm__("$2") = 8;
    __asm__("" : "=r"(index) : "0"(index)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)mode > (unsigned)index) goto fallback; /* FAKE(goto): retain shared dispatch tails */
    index = mode << 2;
    goto **(void **)((char *)states + index); /* FAKE(goto): reproduce the indexed state dispatch */
track:
    obj->actions[1] = obj->actions[0] = trackOpponent;
    return;
hold:
    obj->actions[0] = finishManeuver;
    obj->actions[1] = finishManeuver;
    obj->actions[2] = finishManeuver;
    obj->actions[3] = finishManeuver;
    obj->actions[4] = finishManeuver;
    obj->actions[5] = finishManeuver;
    obj->actions[6] = finishManeuver;
    obj->actions[7] = doMissionActionOne;
    obj->actions[8] = doMissionActionOne;
    return;
special:
    if (obj->mode == 1) {
        obj->actions[1] = obj->actions[0] = doMissionActionTwo;
    } else {
        obj->actions[0] = prepareMissionActionTwo;
        obj->actions[1] = doMissionActionTwo;
    }
    return;
three:
    obj->actions[1] = obj->actions[0] = doMissionActionThree;
    return;
six:
    obj->actions[1] = obj->actions[0] = doMissionActionSix;
    return;
five:
    obj->actions[1] = obj->actions[0] = doMissionActionFive;
    return;
seven:
    obj->actions[1] = obj->actions[0] = doMissionActionSeven;
    return;
eight:
    obj->actions[1] = obj->actions[0] = doMissionActionEight;
    return;
fallback:
    gMissionError = 0x104;
    obj->actions[0] = finishManeuver;
    obj->actions[1] = finishManeuver;
}
