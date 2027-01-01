extern void gteSetDepthSlope(int);
extern void gteSetDepthOffset(int);

void setDepthCueNear(int near, int screen) {
    gteSetDepthSlope((-near << 6) / screen);
    gteSetDepthOffset(0x1400000);
}

void setDepthCueNearWide(int near, int screen) {
    gteSetDepthSlope(-(near * 320) / screen);
    gteSetDepthOffset(0x1400000);
}

void setDepthCueRange(int near, int far, int screen) {
    int distance = far - near;
    int slope;
    register int offset __asm__("$16"); /* FAKE(asm): preserve the offset between depth writes */
    if (distance < 100) return;
    slope = (-near * far) / distance;
    offset = (far << 12) / distance;
    slope = (slope << 8) / screen;
    offset <<= 12;
    gteSetDepthSlope(slope);
    __asm__("" : "=r"(offset) : "0"(offset)); /* FAKE(asm): finish the shift before passing the offset */
    gteSetDepthOffset(offset);
}
