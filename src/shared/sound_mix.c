extern void spuControl(int, int, void *);

void setSoundMix(unsigned char source, unsigned char mode, unsigned char value) {
    unsigned int attr[14];
    if (source == 0) {
        if (mode == 0) {
            attr[0] = 0x400;
            attr[5] = value;
        }
        if (mode == 1) {
            attr[0] = 0x100;
            attr[4] = value;
        }
    }
    if (source == 1) {
        if (mode == 0) {
            attr[0] = 0x800;
            attr[8] = value;
        }
        if (mode == 1) {
            attr[0] = 0x200;
            attr[7] = value;
        }
    }
    spuControl(0, 0x100, attr);
}
