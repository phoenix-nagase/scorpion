#include "stream.h"

extern int gStreamMode, gStreamRetry, gStreamRetries;
extern DmaCallback gStreamDone;
void setStreamRange(int, int, int);

void setStreamMode(int mode, int start, int end, DmaCallback ready, DmaCallback done) {
    setStreamRange(1, start, end);
    gStreamRetry = 0;
    gStreamCallback = ready;
    gStreamMode = mode & 1;
    gStreamDone = done;
}

void setStreamRetry(int retry, int unused, int start, int end, DmaCallback ready, DmaCallback done) {
    setStreamRange(1, start, end);
    gStreamRetry = retry;
    gStreamRetries = 0;
    gStreamMode = 0;
    gStreamCallback = ready;
    gStreamDone = done;
}
