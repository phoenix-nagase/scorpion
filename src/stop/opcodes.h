extern void stopScriptNop(), populateStopRows(), scrollStopRows(), setStopPosition();
extern void uploadStopTexture(), waitStopFrames(), growStopPart(), shrinkStopPart();
extern void setStopDepth(), waitStopRise(), waitStopFall(), waitStopYUp(), waitStopYDown();
extern void hideStopPart(), showStopPart(), scaleStopPart(), setStopPage(), endStopSequence();

struct StopOpcode {
    void (*handler)();
    int argCount;
};

struct StopOpcode gStopOpcodes[] = {
    {stopScriptNop, 0}, {populateStopRows, 0}, {scrollStopRows, 2},
    {setStopPosition, 2}, {uploadStopTexture, 1}, {waitStopFrames, 1},
    {growStopPart, 2}, {shrinkStopPart, 2}, {setStopDepth, 1},
    {waitStopRise, 2}, {waitStopFall, 2}, {waitStopYUp, 2},
    {waitStopYDown, 2}, {hideStopPart, 0}, {showStopPart, 0},
    {scaleStopPart, 2}, {setStopPage, 2}, {endStopSequence, 0}, {stopScriptNop, 0}
};
