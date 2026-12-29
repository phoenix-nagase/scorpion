#include "pilot.h"

int waitFrames(Pilot *, int);
int turnManeuver(Pilot *, int, int);
int followPilot(Pilot *, Pilot *);
int tryClimb(Pilot *, int);
int tryDive(Pilot *, int);
int tryImmelmann(Pilot *);
int trySplitS(Pilot *);
int pilotRollRight(Pilot *);
int pilotRollLeft(Pilot *);
int pilotLoop(Pilot *);

int pilotActionWait(Pilot *obj, int value) {
    return waitFrames(obj, value);
}

int pilotActionRight(Pilot *obj, int value, int speed) {
    return turnManeuver(obj, value, speed);
}

int pilotActionLeft(Pilot *obj, int value, int speed) {
    return turnManeuver(obj, -value, speed);
}

int pilotActionFollow(Pilot *obj) {
    return followPilot(obj, gFlightObjects[0]);
}

int pilotActionClimb(Pilot *obj, int value) {
    return tryClimb(obj, value);
}

int pilotActionDive(Pilot *obj, int value) {
    return tryDive(obj, value);
}

int pilotActionImmelmann(Pilot *obj) {
    return tryImmelmann(obj);
}

int pilotActionSplitS(Pilot *obj) {
    return trySplitS(obj);
}

int pilotActionRollRight(Pilot *obj) {
    return pilotRollRight(obj);
}

int pilotActionRollLeft(Pilot *obj) {
    return pilotRollLeft(obj);
}

int pilotActionLoop(Pilot *obj) {
    return pilotLoop(obj);
}
