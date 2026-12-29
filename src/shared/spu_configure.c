extern int gSpuHandle, gSpuReverbEnabled, gSpuReverbReserved;
extern unsigned int gSpuReverbAddress;
extern int spuHasBlockAtOffset(unsigned int);
extern void spuControl(int, int, void *);

int configureSoundDriver(int enabled) {
    switch (enabled) {
    case 0:
        gSpuReverbEnabled = 0;
        spuControl(gSpuHandle, 0x60, &gSpuReverbEnabled);
        break;
    case 1:
        if (gSpuReverbReserved != 1 && spuHasBlockAtOffset(gSpuReverbAddress)) {
            gSpuReverbEnabled = 0;
            spuControl(gSpuHandle, 0x60, &gSpuReverbEnabled);
        } else {
            gSpuReverbEnabled = enabled;
            spuControl(gSpuHandle, 0x60, &gSpuReverbEnabled);
        }
        break;
    }
    return gSpuReverbEnabled;
}
