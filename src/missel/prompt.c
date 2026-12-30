extern char gSelectionPrompt[], gSelectionPromptHint[];
extern volatile unsigned short gScorePortPressed[];
extern void drawMenuText(int, int, char *);

int showSelectionPrompt(void) {
    drawMenuText(32, 40, gSelectionPrompt);
    drawMenuText(230, 360, gSelectionPromptHint);
    if (gScorePortPressed[0] & 0x820) return 1;
    if (gScorePortPressed[0] & 0x50) return 2;
    return 0;
}
