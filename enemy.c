#include "common.h"
#include<stdlib.h>
#include<time.h>
/*每过24帧尝试生成一架敌机*/
#define ENEMY_SPAWN_TICKS  24
/*每调用2次updataEnemies函数 才让敌机下移一格；数字越大越慢*/
#define ENEMY_MOVE_EVERY 2
static int enemyMoveTimer=0;			/*敌机移动的计数器*/
void initEnemies(Game *g)				/*开始的时候把敌机清空*/
{
	int i;
	for(i=0;i<MAX_ENEMIES;i++){
		g->enemies[i].x=0;
		g->enemies[i].y=0;
		g->enemies[i].alive=0;
	}						/*清空敌机的位置*/
	g->enemyTimer=0;	/*每次开始时计时器归零*/
	enemyMoveTimer=0;
	srand((unsigned int)time(NULL));		/*利用srand利用时间随机生成列号*/
}
void updateEnemies(Game *g)
{
	int i;
	int slot;
	/*每ENEMY_MOVE_EVERY次更新，敌机向下移动一格*/
	enemyMoveTimer++;
	if(enemyMoveTimer>=ENEMY_MOVE_EVERY){
		enemyMoveTimer=0;
	/*活着的敌机向下走一格，超出屏幕就标记为消失*/
		for(i=0;i<MAX_ENEMIES;i++){
			if(g->enemies[i].alive==1){
				g->enemies[i].y++;
			if(g->enemies[i].y>=H){
				g->enemies[i].alive=0;
				}
			}
		}
	}
	/*每ENEMY_SPAWN_TICKS次更新，计时器加一，就是每隔24帧就生成一架新的敌机*/
	g->enemyTimer++;
	if(g->enemyTimer<ENEMY_SPAWN_TICKS){
		return;
	}
	/*找一个空位：alive为0的位置,把新生成的敌机放在空的位置*/
	slot=-1;
	for(i=0;i<MAX_ENEMIES;i++){
		if(g->enemies[i].alive==0){
			slot=i;
			break;
		}
	}
	/*没有空位这一次不再生成新的敌机，下一次再试*/
	if(slot==-1){
		return;
	}
	/*把计时器清零，准备下一轮的生成*/
	g->enemyTimer=0;
	g->enemies[slot].x=rand() % W;		/*产生一个0到W-1的随机数，作为新的敌机的列坐标*/
	g->enemies[slot].y=0;				/*新敌机从最上面开始移动*/
	g->enemies[slot].alive=1;
}
