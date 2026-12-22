#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include "common.h"
int main()
{
    Game game;  //定义了一个Game叫做game
    initgame(&game); //初始化game，函数写在game.c
    while (1) {
    if (_kbhit()) /*kbhit来自windows.h用于检查按键*/{
        int key = _getch();//有按键输入就getchar
        if (key == 'q' || key == 'Q') {
            break;//有q退出
        } else {
            handleKey(&game, key);//根据按键做动作，函数原型在game.c
        }
    }

    if (game.gameOver==0) {
        updateGame(&game);//没结束更新状态，在game.c
    }

    drawGame(&game);//render.c鲁寒涵负责
    Sleep(50);//等待50ms，来自windos.h
}
return 0;
}
