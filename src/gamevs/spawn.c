#include "flight_object.h"

extern u8 gObjectKinds[];

void placeSpecialObject(int i, int type, int id, int frame, int a, int b, PlacementVector *pos, PlacementVector *rot) {
    gFlightObjects[i]->type = type;
    gFlightObjects[i]->model = id + 224;
    gFlightObjects[i]->active = gObjectKinds[id];
    gFlightObjects[i]->frame = frame;
    gFlightObjects[i]->field34 = a;
    gFlightObjects[i]->field3C = b;
    gFlightObjects[i]->position.x = pos->x;
    gFlightObjects[i]->position.y = pos->y;
    gFlightObjects[i]->position.z = pos->z;
    gFlightObjects[i]->rotation.x = rot->x;
    gFlightObjects[i]->rotation.y = rot->y;
    gFlightObjects[i]->rotation.z = rot->z;
}

void placeObject(int i, int active, int type, int id, int frame, int a, int b, PlacementVector *pos, PlacementVector *rot) {
    gFlightObjects[i]->type = type;
    gFlightObjects[i]->model = id;
    gFlightObjects[i]->active = active;
    gFlightObjects[i]->frame = frame;
    gFlightObjects[i]->field34 = a;
    gFlightObjects[i]->field3C = b;
    gFlightObjects[i]->position.x = pos->x;
    gFlightObjects[i]->position.y = pos->y;
    gFlightObjects[i]->position.z = pos->z;
    gFlightObjects[i]->rotation.x = rot->x;
    gFlightObjects[i]->rotation.y = rot->y;
    gFlightObjects[i]->rotation.z = rot->z;
}
