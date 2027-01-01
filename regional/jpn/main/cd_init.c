#include "cd.h"

int cdInitDrive(void);
int bootPrintf(const char *, ...);
extern char gCdInitError[];
void DeliverEvent(u32 event, int spec);
void cdSyncEvent(u8, u8 *);
void cdReadyEvent(u8, u8 *);
void cdDataEvent(u8, u8 *);

void CdInit(void) {
    int retries = 4;

    while (cdInitDrive()) {
        if (retries-- == 0) {
            bootPrintf(gCdInitError);
            return;
        }
    }
    CdSyncCallback(cdSyncEvent);
    setDiscCallback(cdReadyEvent);
    CdDataCallback(cdDataEvent);
}

int VSync(int);
extern void installDiscCalls(void);

/* The alternate initialization path waits between callback registrations. */
void initDiscCalls(void) {
    installDiscCalls();
    VSync(0);
    cdInitDrive();
    VSync(0);
    CdSyncCallback(cdSyncEvent);
    VSync(0);
    setDiscCallback(cdReadyEvent);
    VSync(0);
    CdDataCallback(cdDataEvent);
}

void cdSyncEvent(u8 status, u8 *result) {
    DeliverEvent(0xF0000003, 0x20);
}

void cdReadyEvent(u8 status, u8 *result) {
    DeliverEvent(0xF0000003, 0x40);
}

void cdDataEvent(u8 status, u8 *result) {
    DeliverEvent(0xF0000003, 0x40);
}
