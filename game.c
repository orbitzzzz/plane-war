#include "common.h"
void initGame(Game *g)
{
    g->score = 0;
    g->gameOver = 0;
    g->enemyTimer = 0;

    initPlayer(g);
    initEnemies(g);
    initBullets(g);//游戏开始全部初始化：分数，结束，敌人刷新，玩家。敌人，子弹
}
void updateGame(Game *g)
{
    updateEnemies(g);//更新敌人
    updateBullets(g);//更新子弹
    checkCollisions(g);//检查碰撞
}
void handleKey(Game *g, int key)
{
    if (g->gameOver) {
        if (key == 'r' || key == 'R') {
            initGame(g);//开新游戏
        }
    } else {
        if (key == 'a' || key == 'A' || key == 'd' || key == 'D') {
            updatePlayer(g, key);//开新玩家
        } else if (key == ' ') {
            fireBullet(g);//空格射击
        }
    }//这个函数是根据键盘做出相应指令
}
