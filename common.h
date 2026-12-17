#ifndef COMMON_H
#define COMMON_H

#define W 40
#define H 20
#define MAX_BULLETS 32
#define MAX_ENEMIES 16

typedef struct {
    int x, y;
    int hp;
} Player;

typedef struct {
    int x, y;
    int alive;
} Bullet;

typedef struct {
    int x, y;
    int alive;
} Enemy;

typedef struct {
    Player player;
    Bullet bullets[MAX_BULLETS];
    Enemy enemies[MAX_ENEMIES];
    int score;
    int gameOver;
    int enemyTimer; 
} Game;

void initGame(Game *g);
void updateGame(Game *g);
void handleKey(Game *g, int key);

void initPlayer(Game *g);
void updatePlayer(Game *g, int key);

void initEnemies(Game *g);
void updateEnemies(Game *g);

void initBullets(Game *g);
void fireBullet(Game *g);
void updateBullets(Game *g);
void checkCollisions(Game *g);

void drawGame(const Game *g);

#endif
