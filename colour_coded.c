#include <stdio.h>
#include <string.h>
#include <ncurses.h>
#include"cc_header.h"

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
		l_done = level1(win, l_done);

		if(l_done == 0){
			endwin();
			return 0;
		}

        	l_done = level2(win, l_done);

		if(l_done == 1){
			endwin();
			return 0;
		}
		
		end_game();

	}

	if (strcmp(disp[highlight], "Quit") == 0){
	
		endwin();
	
	}

	return 0;
}
