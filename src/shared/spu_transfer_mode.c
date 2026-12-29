extern int gSpuTransferMode, gSpuHandle;
extern int spuControl(int, int, void *);

void setSpuTransferMode(int mode) {
    int dma;
    switch (mode) {
    case 0:
        dma = 1;
        break;
    case 1:
        dma = 0;
        break;
    default:
        dma = 1;
        break;
    }
    gSpuTransferMode = mode;
    spuControl(gSpuHandle, 0x21, &dma);
}
