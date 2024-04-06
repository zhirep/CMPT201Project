#include <stdio.h>
#include <string.h>
#include <ncurses.h>

typedef struct{
	int x;
	int y;
	char character;
	int l1_done;
	int l2_done;
}Player;

typedef struct{
	int x;
	int y;
	char door;
}Door;

typedef struct{
	int x;
	int y;
	char character;
}Npc;

Player addPlayer(int x, int y);
Door addDoor(int x, int y, char door, int color);
Npc addNpc(int x, int y);
Player movePlayerRight(Player p);
Player movePlayerLeft(Player p);
Player movePlayerUp(Player p);
Player movePlayerDown(Player p);
void is_green(WINDOW *win, Player p, int l_done);
void is_blue(WINDOW *win, Player p, int l_done);
void is_yellow(WINDOW *win, Player p,int l_done);
void is_npc(Player p);
int reached_end(WINDOW *win, Player p);
void draw_level1(WINDOW *win);
void draw_level2(WINDOW *win);
void end_game();
int level1(WINDOW *w, int l_done);
int level2(WINDOW *w, int l_done);
