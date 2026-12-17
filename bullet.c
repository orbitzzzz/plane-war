#include "common.h"

/*
 * Reset every bullet slot when a new game starts.
 * A slot is free when alive is 0.
 */
void initBullets(Game *g) {
    int i;

    if (g == 0) {
        return;
    }

    for (i = 0; i < MAX_BULLETS; i++) {
        g->bullets[i].x = 0;
        g->bullets[i].y = 0;
        g->bullets[i].alive = 0;
    }
}

/*
 * Fire one bullet from the player's current position.
 * The first free array slot is used so the array needs no extra list.
 */
void fireBullet(Game *g) {
    int i;

    if (g == 0 || g->gameOver ||
        g->player.x < 0 || g->player.x >= W ||
        g->player.y <= 0 || g->player.y >= H) {
        return;
    }

    for (i = 0; i < MAX_BULLETS; i++) {
        if (!g->bullets[i].alive) {
            g->bullets[i].x = g->player.x;
            g->bullets[i].y = g->player.y - 1;
            g->bullets[i].alive = 1;
            return;
        }
    }
}

/*
 * Bullets move upward by decreasing y.
 * A bullet is removed as soon as it leaves the top of the map.
 */
void updateBullets(Game *g) {
    int i;

    if (g == 0) {
        return;
    }

    for (i = 0; i < MAX_BULLETS; i++) {
        if (!g->bullets[i].alive) {
            continue;
        }

        g->bullets[i].y--;
        if (g->bullets[i].y < 0) {
            g->bullets[i].alive = 0;
        }
    }
}

/*
 * Check bullet-enemy hits first, then check whether an enemy hit the player.
 * Exact cell equality is enough because this game uses a character grid.
 */
void checkCollisions(Game *g) {
    int i;
    int j;

    if (g == 0 || g->gameOver) {
        return;
    }

    for (i = 0; i < MAX_BULLETS; i++) {
        if (!g->bullets[i].alive) {
            continue;
        }

        for (j = 0; j < MAX_ENEMIES; j++) {
            if (g->enemies[j].alive &&
                g->bullets[i].x == g->enemies[j].x &&
                g->bullets[i].y == g->enemies[j].y) {
                g->bullets[i].alive = 0;
                g->enemies[j].alive = 0;
                g->score++;
                break;
            }
        }
    }

    for (j = 0; j < MAX_ENEMIES; j++) {
        if (g->enemies[j].alive &&
            g->enemies[j].x == g->player.x &&
            g->enemies[j].y == g->player.y) {
            g->gameOver = 1;
            return;
        }
    }
}
