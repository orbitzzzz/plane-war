#include "common.h"
void initGame(Game *g)
{
    g->score = 0;
    g->gameOver = 0;
    g->enemyTimer = 0;

    initPlayer(g);
    initEnemies(g);
    initBullets(g);
}
void updateGame(Game *g)
{
    updateEnemies(g);
    updateBullets(g);
    checkCollisions(g);
}
void handleKey(Game *g, int key)
{
    if (g->gameOver) {
        if (key == 'r' || key == 'R') {
            initGame(g);
        }
    } else {
        if (key == 'a' || key == 'A' || key == 'd' || key == 'D') {
            updatePlayer(g, key);
        } else if (key == ' ') {
            fireBullet(g);
        }
    }
}
