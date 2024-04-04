#include <stdio.h>
#include <string.h>
#include <ncurses.h>
#include"cc_header.h"

Player addPlayer(int x, int y){
	Player p;
	p.x = x;
	p.y = y;
	p.character = '*';

	return p;	
}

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

Npc addNpc(int x, int y){

}

Player movePlayerRight(Player p){

	mvaddch(p.y, p.x, ' ');
	mvaddch(p.y, p.x+1, p.character);
	p.x += 1;

	return p;
}

Player movePlayerLeft(Player p){

        mvaddch(p.y, p.x, ' ');
        mvaddch(p.y, p.x-1, p.character);
        p.x -= 1;

        return p;
}

Player movePlayerUp(Player p){

        mvaddch(p.y, p.x, ' ');
        mvaddch(p.y-1, p.x, p.character);
        p.y -= 1;

        return p;
}

Player movePlayerDown(Player p){

        mvaddch(p.y, p.x, ' ');
        mvaddch(p.y+1, p.x, p.character);
        p.y += 1;

        return p;
}

void is_green(WINDOW *win, Player p, int l_done) {
	if (mvinch(p.y-1, p.x)=='/' ) {
		mvaddch(p.y - 1, p.x, ' ');
		if (l_done == 0) {
			mvaddch(14, 20, ' ');}

		else if (l_done == 1) {
			mvaddch(19, 26, ' ');}}

	else if (mvinch(p.y+1, p.x)=='/') {
		mvaddch(p.y + 1, p.x, ' ');
		if (l_done == 0) {
			mvaddch(14, 20, ' ');}

		else if (l_done == 1) {
			mvaddch(19, 26, ' ');}}

	else if (mvinch(p.y, p.x - 1)=='/') {
		mvaddch(p.y, p.x - 1, ' ');
		if (l_done == 0) {
			mvaddch(14, 20, ' ');}

		else if (l_done == 1) {
			mvaddch(19, 26, ' ');}}
}		

void is_blue(WINDOW *win, Player p, int l_done) {
	if (mvinch(p.y-1, p.x)=='!' ) {
		mvaddch(p.y - 1, p.x, ' ');
		if (l_done == 0) {
			mvaddch(7, 3, ' ');}

		else if (l_done == 1) {
			mvaddch(17, 17, ' ');}}

	else if (mvinch(p.y+1, p.x)=='!') {
		mvaddch(p.y + 1, p.x, ' ');
		if (l_done == 0) {
		        mvaddch(7, 3, ' ');}

                else if (l_done == 1) {
                        mvaddch(17, 17, ' ');}}
}	

void is_yellow(WINDOW *win, Player p, int l_done) {
	if (mvinch(p.y-1, p.x)=='+' ) {
		mvaddch(p.y - 1, p.x, ' ');
		if (l_done == 0) {
                        mvaddch(1, 9, ' ');}

                else if (l_done == 1) {
                        mvaddch(1, 10, ' ');}}

	else if (mvinch(p.y+1, p.x)=='+') {
		mvaddch(p.y + 1, p.x, ' ');
                if (l_done == 0) {
                        mvaddch(1, 9, ' ');}

                else if (l_done == 1) {
                        mvaddch(1, 10, ' ');}}
}	

int reached_end(WINDOW *win, Player p) {
	if (mvinch(p.y - 1, p.x) == '$') {
		p.l1_done = 1;
		clear();
		return 1;}

	if (p.l1_done == 1) {
		p.l2_done = 1;
		clear();
		return 1;}
}

void draw_level1(WINDOW *win) {
	mvprintw(0, 0, "         $            ");
	mvprintw(1, 0, " ________ ___________ ");
	mvprintw(2, 0, "|   |      |   |     |");
	mvprintw(3, 0, "|   |  _   |  _|  _  | ");
	mvprintw(4, 0, "| | |   |    |   |   |");
	mvprintw(5, 0, "| | |_  |_   |  _|  _| ");
	mvprintw(6, 0, "| | | | |    |   |   |");
	mvprintw(7, 0, "| | | | |  __|_  |_  | ");
	mvprintw(8, 0, "| |     | |      |!| |");
	mvprintw(9, 0, "| |_    | |  ____| | |  ");
	mvprintw(10, 0, "| |+| | |          | |");
	mvprintw(11, 0, "| | | | |          | |");
	mvprintw(12, 0, "| | | |_|__________| |");
	mvprintw(13, 0, "|   |_| |          | | ");
	mvprintw(14, 0, "|___| |    ________| |");
	mvprintw(15, 0, "|   | |  _|      |   |");
	mvprintw(16, 0, "| | | | |    |_  |_| | ");
	mvprintw(17, 0, "| | |   |   _|/|   | | ");
	mvprintw(18, 0, "| |        |   |   | | ");
	mvprintw(19, 0, "| |________|_|   __| | ");
	mvprintw(20, 0, "|            |       |");
	mvprintw(21, 0, "|_________   |_______|");
	mvprintw(22, 0, "          |    |" );
	mvprintw(23, 0, "          |    |" );
	mvprintw(24, 0, "          |____|" );
}

void draw_level2(WINDOW *win) {
	mvprintw(0, 0, "          $                ");
	mvprintw(1, 0, " _________ ________________");
	mvprintw(2, 0, "|!|      |        |  |     |");
	mvprintw(3, 0, "| |   _  |   __   |     _  |  ");
	mvprintw(4, 0, "|    |   | |   |    |  | | |");
	mvprintw(5, 0, "|__  |  _| |_  |__  |__| | | ");
	mvprintw(6, 0, "|    | | |   |    | |      |");
	mvprintw(7, 0, "|   _| | |___|___ | | _____| ");
	mvprintw(8, 0, "|  | | |          | |      |");
	mvprintw(9, 0, "|  | | |  ________| |____  |  ");
	mvprintw(10, 0, "|    | |   |      |      | |");
	mvprintw(11, 0, "|____| |__ |   ___|_     | |");
	mvprintw(12, 0, "|      |   |  |     | |  | |");
	mvprintw(13, 0, "|  __  |___|  |  __ | |  | | ");
	mvprintw(14, 0, "| |  | |      | |     |  | |");
	mvprintw(15, 0, "| |  | |  _   | |  ___|  | |");
	mvprintw(16, 0, "|    |     |  | | |      |+|");
	mvprintw(17, 0, "|  __|___  |__|_| |______|_|");
	mvprintw(18, 0, "|    |   | |               |");
	mvprintw(19, 0, "|    | |   |_  |_____   __ | ");
	mvprintw(20, 0, "| |    | |     |     | |   |");
	mvprintw(21, 0, "| |____| |_____|     |_|   | ");
	mvprintw(22, 0, "|    | | |   |   | | |   | |" );
	mvprintw(23, 0, "|__  | | |_  |  _| | |  _| |" );
	mvprintw(24, 0, "|    |       | |/  |   |   |" );
	mvprintw(25, 0, "|____|_______| |___|___|___| ");
	mvprintw(26, 0, "            |    |");
	mvprintw(27, 0, "            |    |");
	mvprintw(28, 0, "            |____|");
}
