extern int gSpuTransferMode, gSpuTransferDone, gSpuEvent;
extern int testSpuEvent(int);

int SpuIsTransferCompleted(int wait) {
    int result;
    if (gSpuTransferMode == 1 || gSpuTransferDone == 1) return 1;
    result = testSpuEvent(gSpuEvent);
    if (wait == 1) {
        while (!result) result = testSpuEvent(gSpuEvent);
        gSpuTransferDone = 1;
    } else if (result == 1) {
        gSpuTransferDone = 1;
    }
    return result;
}

void setSpuTransferActive(int active) {
    if (active == 1) gSpuTransferDone = 0;
    else gSpuTransferDone = 1;
}

int isSpuTransferActive(void) {
    return !gSpuTransferDone;
}
