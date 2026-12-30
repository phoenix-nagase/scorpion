#include "types.h"

void clearObjectHeader(int *obj) {
    obj[11] = 0;
    obj[10] = 0;
    obj[15] = 0;
    obj[13] = 0;
    obj[12] = 0;
}
