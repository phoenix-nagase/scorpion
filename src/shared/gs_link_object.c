#include "types.h"

typedef struct {
    int words[7];
} GsModelRecord;

void gsLinkObject(GsModelRecord *base, GsModelRecord **obj, int index) {
    obj[2] = base + index;
}
