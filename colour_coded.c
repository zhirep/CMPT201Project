#include <stdio.h>
#include <string.h>
#include <ncurses.h>
#include"cc_header.h"

int level1(WINDOW *w, int l_done);
int level2(WINDOW *w, int l_done);

int main(){
	int l_done = 0;
	WINDOW *w = newwin(30, 80, 0, 0);

	level1(w, l_done);
	level2(w, l_done);

	return 0;
}

int level1(WINDOW *w, int l_done) {
	Player p;
	Door d1, d2, d3;
	int ch;
	int loop = 1;

	initscr();	
	noecho();

	draw_level1(w);	

	p = addPlayer(12, 23);
	d1 = addDoor(20, 14, '#', 1);
	d2 = addDoor(3, 7, '&', 2);
	d3 = addDoor(9, 1, '@', 3);

	keypad(stdscr, TRUE);

	while (loop){
		ch = getch();
		refresh();
		if (ch == KEY_RIGHT){
		  if (mvinch(p.y, p.x+1)==' ')
		    p = movePlayerRight(p);}

		else if (ch == KEY_LEFT){
                  if (mvinch(p.y, p.x-1)==' ')
                    p = movePlayerLeft(p);}

                else if (ch == KEY_UP){
                  if (mvinch(p.y-1, p.x)==' ')
                    p = movePlayerUp(p);}

		else if (ch == KEY_DOWN){
                  if (mvinch(p.y+1, p.x)==' ')
                    p = movePlayerDown(p);}

		is_green(w, p, l_done);
		is_blue(w, p, l_done);
		is_yellow(w, p, l_done);
		if (reached_end(w, p) == 1) {
			loop = 0;}}

	endwin();
	l_done = 1;
	return l_done;
}

int level2(WINDOW *w, int l_done) {
	Player p;
	Door d1, d2, d3;
	int ch;
	int loop = 1;
	l_done = 1;

	initscr();	
	noecho();

	draw_level2(w);

	p = addPlayer(14, 27);
	d1 = addDoor(26, 19, '#', 1);
	d2 = addDoor(17, 17, '&', 2);
	d3 = addDoor(10, 1, '@', 3);

	keypad(stdscr, TRUE);

	while (loop){
		ch =getch();
		refresh();
		if (ch == KEY_RIGHT){
		  if (mvinch(p.y, p.x+1)==' ')
		    p = movePlayerRight(p);}

		else if (ch == KEY_LEFT){
                  if (mvinch(p.y, p.x-1)==' ')
                    p = movePlayerLeft(p);}

                else if (ch == KEY_UP){
                  if (mvinch(p.y-1, p.x)==' ')
                    p = movePlayerUp(p);}

		else if (ch == KEY_DOWN){
                  if (mvinch(p.y+1, p.x)==' ')
                    p = movePlayerDown(p);}

		is_green(w, p, l_done);
		is_blue(w, p, l_done);
		is_yellow(w, p,l_done);
		if (reached_end(w, p) == 1) {
			loop = 0;}}
	
	endwin();
	return l_done;
}
