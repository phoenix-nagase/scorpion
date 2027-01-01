#include "launcher.h"

int main(void) {
    initScreen();
    do {
        swapBuffers();
        updateScreen();
        DrawSync(0);
        VSync(0);
        present();
        draw();
    } while (!gFinished);
    StopCallback();
    ResetGraph(3);
    launch();
}
