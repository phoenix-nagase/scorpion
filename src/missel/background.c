extern void setGteBackground(int, int, int);

void scaleMissionColor(int r, int g, int b) {
    setGteBackground(r >> 4, g >> 4, b >> 4);
}
