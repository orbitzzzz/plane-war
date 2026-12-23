#include "common.h"
void initPlayer(Game *g){
    /* 玩家出生在屏幕底部正中间 */
    if (g == 0)
        return;

    g->player.x = W / 2;
    g->player.y = H - 1;

    /* 当前逻辑是撞到敌机就结束，所以初始生命值设为 1 */
    g->player.hp = 1;
}
void updatePlayer(Game *g, int key ){
    if (g == 0 || g->gameOver)
        return;

    if (key == 'a' || key == 'A')
    {
        /* 向左移动，到最左边界后不再移动 */
        if (g->player.x > 0)
            g->player.x--;
    }
    else if (key == 'd' || key == 'D')
    {
        /* 向右移动，到最右边界后不再移动 */
        if (g->player.x < W - 1)
            g->player.x++;
    }
}
