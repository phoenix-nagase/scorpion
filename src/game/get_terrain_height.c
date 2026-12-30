#include "types.h"
extern int gFlightRule;
extern int sampleTerrainHeight(int *), checkOpenBounds(int *), checkClosedBounds(int *);

int getTerrainHeight(int *point) {
    int rule = gFlightRule;

    /* The original dispatcher leaves v0 untouched for unknown rules. */
    switch (rule) {
    case 0: return sampleTerrainHeight(point);
    case 1: return checkOpenBounds(point);
    case 2: return checkClosedBounds(point);
    }
}
