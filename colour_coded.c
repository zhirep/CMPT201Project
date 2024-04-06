#include <stdio.h>
#include <string.h>
#include <ncurses.h>
#include"cc_header.h"

int level1(WINDOW *w, int l_done);
int level2(WINDOW *w, int l_done);

/*!
@param **none**
@return **0**
@note This function starts the game.
*/
int main(){
	int l_done = 0;
	initscr(); noecho(); cbreak();

	WINDOW *win = newwin(5, 150, 50, 50);
	wborder(win, '|', '|', '-', '-', '+', '+', '+', '+');

	start_color();
	init_pair(1, COLOR_RED, COLOR_BLACK);
	attron(COLOR_PAIR(1));
	mvprintw(30, 75, "       ____   ____   _      ____   __ __   ______      ____   ____   ____    ____   ____   ");
	mvprintw(31, 75, "      /  __| /    \\ | |    /    \\ | | | | |  _   \\    /  __| /    \\ |  _ \\  |  __| |  _ \\  ");
	attroff(COLOR_PAIR(1));

	init_pair(2, COLOR_BLUE, COLOR_BLACK);
	attron(COLOR_PAIR(2));
	mvprintw(32, 75, "     |  /    | || | | |    | || | | | | | | |_|  |   |  /    | || | | | | | | |_   | | | | ");
	mvprintw(33, 75, "     |  |    | || | | |    | || | | | | | |  _   /   |  |    | || | | | | | |  _|  | | | |  ");
	attroff(COLOR_PAIR(2));
	

	init_pair(3, COLOR_YELLOW, COLOR_BLACK);
	attron(COLOR_PAIR(3));
	mvprintw(34, 75, "     |  \\___ | || | | |__  | || | | |_| | | | | |    |  \\___ | || | | |_| | | |__  | |_| | ");
	mvprintw(35, 75, "      \\____/ \\____/ \\____/ \\____/ \\_____/ |_| |_|     \\____/ \\____/ \\____/  |____| \\____/ ");
	attroff(COLOR_PAIR(3));
	
	init_pair(4, COLOR_MAGENTA, COLOR_BLACK);
	attron(COLOR_PAIR(4));
	mvprintw(36, 75, "    ____________________________________________________________________________________________  ");
	mvprintw(37, 75, "   /                                                                                            \\ ");
	attroff(COLOR_PAIR(4));

	mvprintw(38, 75, "   \\____________________________________________________________________________________________/ ");

	refresh();
	wrefresh(win);
	keypad(win, true);

	char *disp[] = {"Start", "Quit"};
	int highlight = 0;
	int readKey = 0;
	while (readKey != '\n') {  
		for (int i = 0; i < 2; i ++) {
			if (i == highlight)	 {
				wattron(win, A_REVERSE);}
		mvwprintw(win, i + 1, 75, "%s", disp[i]);
		wattroff(win, A_REVERSE);}
		
		wrefresh(win);
		readKey = wgetch(win);
		if ((readKey == KEY_UP) && (highlight != 0)) {
			highlight--;}
		else if ((readKey == KEY_DOWN) && (highlight != 2)) {
			highlight++;}}
	
	if (strcmp(disp[highlight], "Start") == 0) {
		clear();
		level1(win, l_done);
        	level2(win, l_done);
		end_game();

	}

	if (strcmp(disp[highlight], "Quit") == 0){
	
		endwin();
	
	}

	return 0;
}

/*!
@param **w** - a struct for the window. **l_done** - integer value.
@return **l_done** - integer value.
@note This function draws everything needed for level 1.
*/
int level1(WINDOW *w, int l_done) {
	Player p;
	Npc n;
	Door d1, d2, d3;
	int ch;
	int loop = 1;

	initscr();	
	noecho();

	draw_level1(w);	

	p = addPlayer(112, 43);
	n = addNpc(114, 43);
	d1 = addDoor(120, 34, '#', 1);
	d2 = addDoor(103, 27, '&', 2);
	d3 = addDoor(109, 21, '@', 3);

	int paused = 0;

	keypad(stdscr, TRUE);

	while (loop){
		ch = getch();
		refresh();
		if (ch == 70 && paused == 0){
			paused = 1;
		}

		else if (ch == 70 && paused == 1){
			paused = 0;
		}

		else if (ch == 71 && paused == 0){
			endwin();
		}
		
		else if (ch == KEY_RIGHT && paused == 0){
		  if (mvinch(p.y, p.x+1)==' ')
		    p = movePlayerRight(p);}

		else if (ch == KEY_LEFT && paused == 0){
                  if (mvinch(p.y, p.x-1)==' ')
                    p = movePlayerLeft(p);}

                else if (ch == KEY_UP && paused == 0){
                  if (mvinch(p.y-1, p.x)==' ')
                    p = movePlayerUp(p);}

		else if (ch == KEY_DOWN && paused == 0){
                  if (mvinch(p.y+1, p.x)==' ')
                    p = movePlayerDown(p);}

		is_green(w, p, l_done);
		is_blue(w, p, l_done);
		is_yellow(w, p, l_done);
		is_npc(w, p);
		if (reached_end(w, p) == 1) {
			loop = 0;}}

	endwin();
	l_done = 1;
	return l_done;
}

/*!
@param **w** - a struct for the window. **l_done** - integer value.
@return **l_done** - integer value.
@note This function draws everything needed for level 2.
*/
int level2(WINDOW *w, int l_done) {
	Player p;
	Door d1, d2, d3;
	int ch;
	int loop = 1;
	l_done = 1;

	initscr();	
	noecho();

	draw_level2(w);

	p = addPlayer(114, 47);
	d1 = addDoor(126, 39, '#', 1);
	d2 = addDoor(117, 37, '&', 2);
	d3 = addDoor(110, 21, '@', 3);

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
