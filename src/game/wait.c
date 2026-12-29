#include "types.h"

typedef struct {
    u8 pad[0x118];
    int state;
    u8 pad11C[0x1C];
    int remaining;
} Script;

int waitFrames(Script *s, int frames) {
    switch (s->state) {
    case 0:
        s->remaining = frames;
        s->state++;
        /* fall through */
    case 1:
        if (!s->remaining) {
            s->state = 0;
            return 2;
        }
        s->remaining--;
        break;
    default:
        s->state = 0;
    }
    return 0;
}
