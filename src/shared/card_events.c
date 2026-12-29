extern int disableSpuEvent(int), enableSpuEvent(int), testSpuEvent(int);
extern int openSpuEvent(int, int, int, void (*)(void));
extern void EnterCriticalSection(void), ExitCriticalSection(void), ChangeClearPAD(int);
extern int cardClose(int), cardInfo(unsigned char);
extern void cardInit(int), cardStart(void), cardSetup(void), cardSetPad(int);
extern int gCardResult, gCardPending, gCardFile, gCardLoadResult;
extern short gCardLoaded, gCardLoaded2;
extern int gCardDoneEvent;
extern int gCardErrorEvent;
extern int gCardTimeoutEvent;
extern int gCardChangedEvent;
extern int gCardHwDoneEvent;
extern int gCardHwErrorEvent;
extern int gCardHwTimeoutEvent;
extern int gCardHwChangedEvent;

void cardOnDone(void) {
    gCardPending = 0;
    gCardResult = 0;
    disableSpuEvent(gCardDoneEvent);
    disableSpuEvent(gCardErrorEvent);
    disableSpuEvent(gCardTimeoutEvent);
    disableSpuEvent(gCardChangedEvent);
    cardClose(gCardFile);
}

void cardOnError(void) {
    gCardPending = 0;
    gCardResult = -1;
    disableSpuEvent(gCardDoneEvent);
    disableSpuEvent(gCardErrorEvent);
    disableSpuEvent(gCardTimeoutEvent);
    disableSpuEvent(gCardChangedEvent);
    cardClose(gCardFile);
}

void cardOnTimeout(void) {
    gCardPending = 0;
    gCardResult = -2;
    disableSpuEvent(gCardDoneEvent);
    disableSpuEvent(gCardErrorEvent);
    disableSpuEvent(gCardTimeoutEvent);
    disableSpuEvent(gCardChangedEvent);
    cardClose(gCardFile);
}

void cardOnChanged(void) {
    gCardPending = 0;
    gCardResult = -3;
    disableSpuEvent(gCardDoneEvent);
    disableSpuEvent(gCardErrorEvent);
    disableSpuEvent(gCardTimeoutEvent);
    disableSpuEvent(gCardChangedEvent);
    cardClose(gCardFile);
}

void openCardCallbacks(void) {
    EnterCriticalSection();
    gCardDoneEvent = openSpuEvent(0xF4000001, 4, 0x1000, cardOnDone);
    gCardErrorEvent = openSpuEvent(0xF4000001, 32768, 0x1000, cardOnError);
    gCardTimeoutEvent = openSpuEvent(0xF4000001, 256, 0x1000, cardOnTimeout);
    gCardChangedEvent = openSpuEvent(0xF4000001, 8192, 0x1000, cardOnChanged);
    enableSpuEvent(gCardDoneEvent);
    enableSpuEvent(gCardErrorEvent);
    enableSpuEvent(gCardTimeoutEvent);
    enableSpuEvent(gCardChangedEvent);
    ExitCriticalSection();
    gCardPending = 1;
    testSpuEvent(gCardDoneEvent);
    testSpuEvent(gCardErrorEvent);
    testSpuEvent(gCardTimeoutEvent);
    testSpuEvent(gCardChangedEvent);
}

void openCardEvents(void) {
    EnterCriticalSection();
    gCardDoneEvent = openSpuEvent(0xF4000001, 4, 0x2000, 0);
    gCardErrorEvent = openSpuEvent(0xF4000001, 32768, 0x2000, 0);
    gCardTimeoutEvent = openSpuEvent(0xF4000001, 256, 0x2000, 0);
    gCardChangedEvent = openSpuEvent(0xF4000001, 8192, 0x2000, 0);
    gCardHwDoneEvent = openSpuEvent(0xF0000011, 4, 0x2000, 0);
    gCardHwErrorEvent = openSpuEvent(0xF0000011, 32768, 0x2000, 0);
    gCardHwTimeoutEvent = openSpuEvent(0xF0000011, 256, 0x2000, 0);
    gCardHwChangedEvent = openSpuEvent(0xF0000011, 8192, 0x2000, 0);
    enableSpuEvent(gCardDoneEvent);
    enableSpuEvent(gCardErrorEvent);
    enableSpuEvent(gCardTimeoutEvent);
    enableSpuEvent(gCardChangedEvent);
    enableSpuEvent(gCardHwDoneEvent);
    enableSpuEvent(gCardHwErrorEvent);
    enableSpuEvent(gCardHwTimeoutEvent);
    enableSpuEvent(gCardHwChangedEvent);
    ExitCriticalSection();
}

void disableCardEvents(void) {
    disableSpuEvent(gCardDoneEvent);
    disableSpuEvent(gCardErrorEvent);
    disableSpuEvent(gCardTimeoutEvent);
    disableSpuEvent(gCardChangedEvent);
    disableSpuEvent(gCardHwDoneEvent);
    disableSpuEvent(gCardHwErrorEvent);
    disableSpuEvent(gCardHwTimeoutEvent);
    disableSpuEvent(gCardHwChangedEvent);
}

void clearCardEvents(void) {
    testSpuEvent(gCardDoneEvent);
    testSpuEvent(gCardErrorEvent);
    testSpuEvent(gCardTimeoutEvent);
    testSpuEvent(gCardChangedEvent);
}

void clearCardHwEvents(void) {
    testSpuEvent(gCardHwDoneEvent);
    testSpuEvent(gCardHwErrorEvent);
    testSpuEvent(gCardHwTimeoutEvent);
    testSpuEvent(gCardHwChangedEvent);
}

int waitCardEvents(void) {
loop: /* FAKE(goto): preserve the event poll back edge */
    {
        if (testSpuEvent(gCardDoneEvent) == 1) return gCardResult = 0;
        if (testSpuEvent(gCardErrorEvent) == 1) return gCardResult = -1;
        if (testSpuEvent(gCardTimeoutEvent) == 1) return gCardResult = -2;
        if (testSpuEvent(gCardChangedEvent) == 1) return gCardResult = -3;
        goto loop;
    }
}

int waitCardHwEvents(void) {
loop: /* FAKE(goto): preserve the event poll back edge */
    {
        if (testSpuEvent(gCardHwDoneEvent) == 1) return gCardResult = 0;
        if (testSpuEvent(gCardHwErrorEvent) == 1) return gCardResult = -1;
        if (testSpuEvent(gCardHwTimeoutEvent) == 1) return gCardResult = -2;
        if (testSpuEvent(gCardHwChangedEvent) == 1) return gCardResult = -3;
        goto loop;
    }
}

void initMenuCards(void) {
    cardInit(1);
    cardStart();
    cardSetup();
    cardSetPad(0);
    ChangeClearPAD(0);
    gCardLoaded = gCardLoaded2 = 0;
    gCardLoadResult = 0;
    gCardResult = 0;
    gCardPending = 0;
}

int pollMenuCard(unsigned char port) {
    openCardEvents();
    clearCardEvents();
    cardInfo(port);
    waitCardEvents();
    disableCardEvents();
    return gCardResult;
}

int startMenuCardPoll(unsigned char port) {
    openCardCallbacks();
    clearCardEvents();
    if (cardInfo(port) != 1) {
        cardOnDone();
        return -4;
    }
    return 0;
}
