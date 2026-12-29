extern int gSpuHandle, gSpuTransferMode, gSpuReverbEnabled, gSpuReverbReserved;
extern unsigned int gSpuReverbAddress;
extern int gSpuState24, gSpuEvent, gSpuState30, gSpuState34, gSpuStarted, gSpuDefaultParam;
extern int gSpuWorkArea, gSpuState98, gSpuState9C;
extern short gSpuState94, gSpuState96;
extern void ResetCallback(void);
extern void initializeSpuRegisters(int);
extern void startSpuTransfer(void);
extern void spuControl(int, int, void *);
extern void EnterCriticalSection(void), ExitCriticalSection(void);
extern int openSpuTransfer(int, int);
extern int openSpuEvent(unsigned int, int, int, int);
extern void enableSpuEvent(int), disableSpuEvent(int), closeSpuEvent(int);

extern int closeSpuTransfer(int);

void SpuInit(void) {
    ResetCallback();
    initializeSpuRegisters(0);
    startSpuTransfer();
    gSpuReverbEnabled = 0;
    gSpuReverbReserved = 0;
    gSpuWorkArea = 0;
    gSpuState94 = 0;
    gSpuState96 = 0;
    gSpuState98 = 0;
    gSpuState9C = 0;
    gSpuReverbAddress = gSpuDefaultParam;
    spuControl(gSpuHandle, 0x61, &gSpuReverbAddress);
    gSpuTransferMode = 0;
    spuControl(gSpuHandle, 0x21, &gSpuTransferMode);
    gSpuState24 = 0;
    gSpuState30 = 0;
    gSpuState34 = 0;
}

void SpuInitHot(void) {
    ResetCallback();
    initializeSpuRegisters(1);
    startSpuTransfer();
    gSpuReverbEnabled = 0;
    gSpuReverbReserved = 0;
    gSpuWorkArea = 0;
    gSpuState94 = 0;
    gSpuState96 = 0;
    gSpuState98 = 0;
    gSpuState9C = 0;
    gSpuReverbAddress = gSpuDefaultParam;
    spuControl(gSpuHandle, 0x61, &gSpuReverbAddress);
    gSpuTransferMode = 0;
    spuControl(gSpuHandle, 0x21, &gSpuTransferMode);
    gSpuState24 = 0;
    gSpuState30 = 0;
    gSpuState34 = 0;
}

void startSpuTransfer(void) {
    if (!gSpuStarted) {
        gSpuStarted = 1;
        EnterCriticalSection();
        gSpuHandle = openSpuTransfer(0, 3);
        gSpuEvent = openSpuEvent(0xF0000009, 0x20, 0x2000, 0);
        enableSpuEvent(gSpuEvent);
        ExitCriticalSection();
    }
}

void stopSoundDriver(void) {
    if (gSpuStarted == 1) {
        gSpuStarted = 0;
        EnterCriticalSection();
        closeSpuTransfer(gSpuHandle);
        disableSpuEvent(gSpuEvent);
        closeSpuEvent(gSpuEvent);
        ExitCriticalSection();
    }
}
