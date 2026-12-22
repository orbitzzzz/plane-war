#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include "common.h"
int main()
{
    Game game;
    initgame(&game);
    while (1) {
    if (_kbhit()) {
        int key = _getch();
        if (key == 'q' || key == 'Q') {
            break;
        } else {
            handleKey(&game, key);
        }
    }

    if (game.gameOver==0) {
        updateGame(&game);
    }

    drawGame(&game);
    Sleep(50);
}
return 0;
}
