#include "flight_object.h"

typedef struct { int index, value; } OrderEntry;
extern OrderEntry gObjectOrder[];

int reserveObjectSlot(int index, int count) {
    int i = 0;
    if (gObjectOrder[0].index == -1) {
        return 0;
    }
    for (; i < count; i++) {
        if (gFlightObjects[index]->order < gFlightObjects[gObjectOrder[i].index]->order) {
            while (count > i) {
                gObjectOrder[count].index = gObjectOrder[count - 1].index;
                gObjectOrder[count].value = gObjectOrder[count - 1].value;
                count--;
            }
            return i;
        }
    }
    return i;
}
