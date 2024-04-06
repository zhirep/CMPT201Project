#include <stdio.h>
#include <string.h>
#include <ncurses.h>
#include"cc_header.h"

/*!
@param **x** & **y** - integer values.
@return **p** a struct for the Player.
@note This functions creates the struct for the player.
*/
Player addPlayer(int x, int y){
	Player p;
	p.x = x;
	p.y = y;
	p.character = '*';
	
	start_color();
	init_pair(4, COLOR_MAGENTA, COLOR_BLACK);
        attron(COLOR_PAIR(4));
        mvaddch(p.y, p.x, p.character);
        attroff(COLOR_PAIR(4));

	return p;	
}

/*!
@param **x**, **y**, & **color** - integer values. **door** - a character.
@return **d** - a struct for the Door.
@note This functions creates the struct for the doors.
*/
Door addDoor(int x, int y, char door, int color){ 
	Door d;
	d.x = x;
	d.y = y;
	d.door = door;
	start_color();

	if (color == 1) {
		init_pair(1, COLOR_GREEN, COLOR_BLACK);
		attron(COLOR_PAIR(1));
		mvaddch(y, x, d.door);
		attroff(COLOR_PAIR(1));}

	else if (color == 2) {
		init_pair(2, COLOR_BLUE, COLOR_BLACK);
		attron(COLOR_PAIR(2));
		mvaddch(y, x, d.door);
		attroff(COLOR_PAIR(2));}

	else if (color == 3) {
		init_pair(3, COLOR_YELLOW, COLOR_BLACK);
		attron(COLOR_PAIR(3));
		mvaddch(y, x, d.door);
		attroff(COLOR_PAIR(3));}

	return d;
}

/*!
@param **x** & **y** - integer values.
@return **n** - a struct for the Npc.
@note This functions creates the struct for the Npc.
*/
Npc addNpc(int x, int y){
	Npc n;
	n.x = x;
	n.y = y;
	n.character = '*';
	//start_color();

	//init_pair(5, COLOR_CYAN, COLOR_BLACK);
	//attron(COLOR_PAIR(5));
	mvaddch(n.y, n.x, n.character);
	//attroff(COLOR_PAIR(5));

	return n;
}

/*!
@param **p** - a struct.
@return **p** - a struct.
@note This function allows the player to move to the right.
*/
Player movePlayerRight(Player p){
	start_color();
	mvaddch(p.y, p.x, ' ');

	init_pair(4, COLOR_MAGENTA, COLOR_BLACK);
	attron(COLOR_PAIR(4));
	mvaddch(p.y, p.x+1, p.character);
	attroff(COLOR_PAIR(4));

	p.x += 1;

	return p;
}

/*!
@param **p** - a struct.
@return **p** - a struct.
@note This function allows the player to move to the left.
*/
Player movePlayerLeft(Player p){
	start_color();
        mvaddch(p.y, p.x, ' ');

	init_pair(4, COLOR_MAGENTA, COLOR_BLACK);
	attron(COLOR_PAIR(4));
        mvaddch(p.y, p.x-1, p.character);
	attroff(COLOR_PAIR(4));
        p.x -= 1;

        return p;
}

/*!
@param **p** - a struct.
@return **p** - a struct.
@note This function allows the player to move to up.
*/
Player movePlayerUp(Player p){
	start_color();
        mvaddch(p.y, p.x, ' ');

	init_pair(4, COLOR_MAGENTA, COLOR_BLACK);
	attron(COLOR_PAIR(4));
        mvaddch(p.y-1, p.x, p.character);
	attroff(COLOR_PAIR(4));
        p.y -= 1;

        return p;
}

/*!
@param **p** - a struct.
@return **p** - a struct.
@note This function allows the player to move to down.
*/
Player movePlayerDown(Player p){
	start_color();
        mvaddch(p.y, p.x, ' ');

	init_pair(4, COLOR_MAGENTA, COLOR_BLACK);
	attron(COLOR_PAIR(4));
        mvaddch(p.y+1, p.x, p.character);
	attroff(COLOR_PAIR(4));
        p.y += 1;

        return p;
}

/*!
@param **win** - a window. **p** - a struct. **l_done** - an integer value.
@return **none**
@note This function checks if there is a key near the player. If so, the door corresponding to that key opens.
*/
void is_green(WINDOW *win, Player p, int l_done) {
	if (mvinch(p.y-1, p.x)=='/' ) {
		mvaddch(p.y - 1, p.x, ' ');
		if (l_done == 0) {
			mvaddch(34, 120, ' ');}

		else if (l_done == 1) {
			mvaddch(39, 126, ' ');}}

	else if (mvinch(p.y+1, p.x)=='/') {
		mvaddch(p.y + 1, p.x, ' ');
		if (l_done == 0) {
			mvaddch(34, 120, ' ');}

		else if (l_done == 1) {
			mvaddch(39, 126, ' ');}}

	else if (mvinch(p.y, p.x - 1)=='/') {
		mvaddch(p.y, p.x - 1, ' ');
		if (l_done == 0) {
			mvaddch(34, 120, ' ');}

		else if (l_done == 1) {
			mvaddch(39, 126, ' ');}}

	return;
}		

/*!
@param **win** - a window. **p** - a struct. **l_done** - an integer value.
@return **none**
@note This function checks if there is a key near the player. If so, the door corresponding to that key opens.
*/
void is_blue(WINDOW *win, Player p, int l_done) {
	if (mvinch(p.y-1, p.x)=='!' ) {
		mvaddch(p.y - 1, p.x, ' ');
		if (l_done == 0) {
			mvaddch(27, 103, ' ');}

		else if (l_done == 1) {
			mvaddch(37, 117, ' ');}}

	else if (mvinch(p.y+1, p.x)=='!') {
		mvaddch(p.y + 1, p.x, ' ');
		if (l_done == 0) {
		        mvaddch(27, 103, ' ');}

                else if (l_done == 1) {
                        mvaddch(37, 117, ' ');}}

	return;
}	

/*!
@param **win** - a window. **p** - a struct. **l_done** - an integer value.
@return **none**
@note This function checks if there is a key near the player. If so, the door corresponding to that key opens.
*/
void is_yellow(WINDOW *win, Player p, int l_done) {
	if (mvinch(p.y-1, p.x)=='+' ) {
		mvaddch(p.y - 1, p.x, ' ');
		if (l_done == 0) {
                        mvaddch(21, 109, ' ');}

                else if (l_done == 1) {
                        mvaddch(21, 110, ' ');}}

	else if (mvinch(p.y+1, p.x)=='+') {
		mvaddch(p.y + 1, p.x, ' ');
                if (l_done == 0) {
                        mvaddch(21, 109, ' ');}

                else if (l_done == 1) {
                        mvaddch(21, 110, ' ');}}

	return;
}	

/*!
@param **win** - a window. **p** - a struct.
@return **none**
@note This function checks if the player is near the npc, and prints out instructions.
*/
void is_npc(Player p) {
	initscr(); noecho(); cbreak();
	start_color();
	int readKey = 0;
	WINDOW *win = newwin(30, 80, 1, 1);
	keypad(win, TRUE);

      	if ((mvinch(p.y, p.x-1)=='*' ) || (mvinch(p.y, p.x+1)=='*')){

		while (readKey != '\n') {
			mvprintw(1, 1, "The /, !, and + are keys to the coloured doors of the maze.");
			init_pair(1, COLOR_GREEN, COLOR_BLACK);
			attron(COLOR_PAIR(1));
			mvprintw(2, 1, "/ opens green.");
			attroff(COLOR_PAIR(1));

			init_pair(2, COLOR_BLUE, COLOR_BLACK);
			attron(COLOR_PAIR(2));
			mvprintw(3, 1, "! opens blue.");
			attroff(COLOR_PAIR(2));

			init_pair(3, COLOR_YELLOW, COLOR_BLACK);
			attron(COLOR_PAIR(3));
			mvprintw(4, 1, "+ opens yellow.");
			attroff(COLOR_PAIR(3));
			
			mvprintw(5, 1, "Press P to Pause.");
			mvprintw(6, 1, "Press Q to Quit.");
			mvprintw(7, 1, "Good luck!");
			mvprintw(8, 1, "Press ENTER to continue.");
			refresh();

			readKey = wgetch(win);}

		for (int i = 0; i < 9; i++) {
		mvprintw(i, 1, "                                                              ");}
        }
	return;
}

/*!
@param **win** - a window. **p** - a struct.
@return **1**
@note This function checks if the player has reached the end of the maze.
*/
int reached_end(WINDOW *win, Player p) {
	if (mvinch(p.y - 1, p.x) == '$') {
		p.l1_done = 1;
		clear();
		return 1;}

	if (p.l1_done == 1) {
		p.l2_done = 1;
		end_game(win);
		clear();
		return 1;}

	return 0;
}

/*!
@param **win** - a window.
@return **none**
@note This function draws the level 1 maze.
*/
void draw_level1(WINDOW *win) {
	mvprintw(20, 100, "         $            ");
	mvprintw(21, 100, " ________ ___________ ");
	mvprintw(22, 100, "|   |      |   |     |");
	mvprintw(23, 100, "|   |  _   |  _|  _  | ");
	mvprintw(24, 100, "| | |   |    |   |   |");
	mvprintw(25, 100, "| | |_  |___ |  _|  _| ");
	mvprintw(26, 100, "| | | | |    |   |   |");
	mvprintw(27, 100, "| | | | |  __|_  |_  | ");
	mvprintw(28, 100, "| |     | |      |!| |");
	mvprintw(29, 100, "| |_    | |  ____| | |  ");
	mvprintw(30, 100, "| |+| | |    |__   | |");
	mvprintw(31, 100, "| | | | |          | |");
	mvprintw(32, 100, "| | | |_|__________| |");
	mvprintw(33, 100, "|   |_| |          | | ");
	mvprintw(34, 100, "|___| |    ________| |");
	mvprintw(35, 100, "|   | |  _|      |   |");
	mvprintw(35, 100, "|   | |  _|      |   |");
	mvprintw(36, 100, "| | | | |    |_  |_| | ");
	mvprintw(37, 100, "| | |   |   _|/|   | | ");
	mvprintw(38, 100, "| |        |   |   | | ");
	mvprintw(39, 100, "| |________|_|   __| | ");
	mvprintw(40, 100, "|            |       |");
	mvprintw(41, 100, "|_________   |_______|");
	mvprintw(42, 100, "          |    |" );
	mvprintw(43, 100, "          |    |" );
	mvprintw(44, 100, "          |____|" );

	return;
}

/*!
@param **win** - a window.
@return **none**
@note This function draws the level 2 maze.
*/
void draw_level2(WINDOW *win) {
	mvprintw(20, 100, "          $                ");
	mvprintw(21, 100, " _________ ________________");
	mvprintw(22, 100, "|!|      |        |  |     |");
	mvprintw(23, 100, "| |   _  |   __   |     _  |  ");
	mvprintw(24, 100, "|    |   | |   |    |  | | |");
	mvprintw(25, 100, "|__  |  _| |_  |__  |__| | | ");
	mvprintw(26, 100, "|    | | |   |    | |      |");
	mvprintw(27, 100, "|   _| | |___|___ | | _____| ");
	mvprintw(28, 100, "|  | | |          | |      |");
	mvprintw(29, 100, "|  | | |  ________| |____  |  ");
	mvprintw(30, 100, "|    | |   |      |      | |");
	mvprintw(31, 100, "|____| |__ |   ___|_     | |");
	mvprintw(32, 100, "|      |   |  |     | |  | |");
	mvprintw(33, 100, "|  __  |___|  |  __ | |  | | ");
	mvprintw(34, 100, "| |  | |      | |     |  | |");
	mvprintw(35, 100, "| |  | |  _   | |  ___|  | |");
	mvprintw(36, 100, "|    |     |  | | |      |+|");
	mvprintw(37, 100, "|  __|___  |__|_| |______|_|");
	mvprintw(38, 100, "|    |   | |               |");
	mvprintw(39, 100, "|    | |   |_  |_____   __ | ");
	mvprintw(40, 100, "| |    | |     |     | |   |");
	mvprintw(41, 100, "| |____| |_____|     |_|   | ");
	mvprintw(42, 100, "|    | | |   |   | | |   | |" );
	mvprintw(43, 100, "|__  | | |_  |  _| | |  _| |" );
	mvprintw(44, 100, "|    |       | |/  |   |   |" );
	mvprintw(45, 100, "|____|_______| |___|___|___| ");
	mvprintw(46, 100, "            |    |");
	mvprintw(47, 100, "            |    |");
	mvprintw(48, 100, "            |____|");

	return;
}

/*!
@param **win** - a window.
@return **none**
@note This function draws the "congrats" text when the player finishes the game.
*/
void end_game() {
	initscr(); noecho(); cbreak();
	WINDOW *win = newwin(5, 150, 50, 50);
	start_color();

	init_pair(5, COLOR_RED, COLOR_BLACK);
	attron(COLOR_PAIR(5));
	mvprintw(30, 100, " ___  ___  _   _  ____   ____   ____  _____  ____   _ " );
	mvprintw(31, 100, "/  _||   || \\ | ||  __| |    | |    ||_   _||   _| | |");
	attroff(COLOR_PAIR(5));

	init_pair(6, COLOR_BLUE, COLOR_BLACK);
	attron(COLOR_PAIR(6));
	mvprintw(32, 100, "| |  | | ||  \\| || |  _ | | _| | |  |  | |  |_ |_  | |");
	attroff(COLOR_PAIR(6));

	init_pair(7, COLOR_YELLOW, COLOR_BLACK);
	attron(COLOR_PAIR(7));
	mvprintw(33, 100, "| |_ | | ||     || |_| || __ \\ | __ |  | |  __|  | |_|");
	attroff(COLOR_PAIR(7));

	init_pair(8, COLOR_MAGENTA, COLOR_BLACK);
	attron(COLOR_PAIR(8));
	mvprintw(34, 100, "\\___||___||_|\\__||_____||_| |_\\|_||_|  |_| |_____|  o ");
	attroff(COLOR_PAIR(8));
	
	keypad(win, TRUE);
	int readKey = 0;

	while (readKey != '\n') {
		mvprintw(36, 100, "                 Press Enter to quit.");
		readKey = wgetch(win);
		refresh();}

	endwin();
	return;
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
	int quit = 0;

	initscr();	
	noecho();

	draw_level1(w);	

	p = addPlayer(112, 43);
	n = addNpc(114, 43);
	d1 = addDoor(120, 34, '#', 1);
	d2 = addDoor(103, 27, '&', 2);
	d3 = addDoor(109, 21, '@', 3);

	keypad(stdscr, TRUE);

	while (loop){
		ch = getch();
		refresh();
		
		if (ch == 112) {
			ch = getch();
			while (ch != 112) {
				ch = getch();
				mvprintw(50, 110, "Paused.");}
		mvprintw(50, 110, "       ");}

		if (ch == 113){
			quit = 1;
			mvprintw(50, 103, "Quit the game? Y/N.");
			while(quit == 1){
				ch = getch();
				if(ch == 121){
					endwin();
					l_done = 0;
					return l_done;
				}else if(ch == 110){
					quit = 0;
				}
			}
		mvprintw(50, 103, "                    ");
		}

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
		is_npc(p);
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
	int quit = 0;

	initscr();	
	noecho();

	draw_level2(w);

	p = addPlayer(114, 47);
	d1 = addDoor(126, 39, '#', 1);
	d2 = addDoor(117, 37, '&', 2);
	d3 = addDoor(110, 21, '@', 3);

	keypad(stdscr, TRUE);

	while (loop){
		ch = getch();
		refresh();

		if (ch == 112) {
			ch = getch();
			while (ch != 112) {
				ch = getch();
				mvprintw(50, 110, "Paused.");}
		mvprintw(50, 110, "       ");}

		if (ch == 113){
			quit = 1;
			mvprintw(50, 103, "Quit the game? Y/N.");
			while(quit == 1){
				ch = getch();
				if(ch == 121){
					endwin();
					l_done = 1;
					return l_done;
				}else if(ch == 110){
					quit = 0;
				}
			}
		mvprintw(50, 103, "                    ");
		}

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
	l_done = 2;
	return l_done;
}
