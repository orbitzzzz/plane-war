#include <stdio.h>
#include <windows.h>
#include "common.h"

/*
 * Convert the current game state to a character grid and print it.
 * The cursor is moved to the top-left corner so each frame replaces the last.
 */
void drawGame(const Game *g) {
    char screen[H][W + 1];
    COORD home;
    HANDLE console;
    int x;
    int y;
    int i;

    if (g == 0) {
        return;
    }

    /* Start with an empty map; every row keeps a '\0' for printf. */
    for (y = 0; y < H; y++) {
        for (x = 0; x < W; x++) {
            screen[y][x] = ' ';
        }
        screen[y][W] = '\0';
    }

    /* Draw enemies first so bullets and the player appear on top if overlapped. */
    for (i = 0; i < MAX_ENEMIES; i++) {
        if (g->enemies[i].alive &&
            g->enemies[i].x >= 0 && g->enemies[i].x < W &&
            g->enemies[i].y >= 0 && g->enemies[i].y < H) {
            screen[g->enemies[i].y][g->enemies[i].x] = 'E';
        }
    }

    for (i = 0; i < MAX_BULLETS; i++) {
        if (g->bullets[i].alive &&
            g->bullets[i].x >= 0 && g->bullets[i].x < W &&
            g->bullets[i].y >= 0 && g->bullets[i].y < H) {
            screen[g->bullets[i].y][g->bullets[i].x] = '*';
        }
    }

    if (g->player.x >= 0 && g->player.x < W &&
        g->player.y >= 0 && g->player.y < H) {
        screen[g->player.y][g->player.x] = 'P';
    }

    /*
     * The Windows console API lets us overwrite the previous frame.
     * The bounds checks above prevent a bad coordinate from writing outside screen.
     */
    home.X = 0;
    home.Y = 0;
    console = GetStdHandle(STD_OUTPUT_HANDLE);
    if (console != NULL && console != INVALID_HANDLE_VALUE) {
        SetConsoleCursorPosition(console, home);
    }

    /* Print status first, followed by the fixed-size game map. */
    printf("Score: %-30d\n", g->score);
    for (y = 0; y < H; y++) {
        printf("%s\n", screen[y]);
    }

    if (g->gameOver) {
        printf("%-40s\n", "Game Over - Press R to restart");
    } else {
        printf("%-40s\n", "A/D move  Space fire  Q quit");
    }
    fflush(stdout);
}
