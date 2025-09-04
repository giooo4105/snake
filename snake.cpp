#include <allegro.h>
//#include <conio.h>
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <iostream>
#include <allegro.h>
#include <stdlib.h>
#include <unistd.h>
#include <chrono>
#include <thread>
using namespace std;

struct cell{
	int i;
	int j;
};

const int b_screen = 1000;
const int h_screen = 1000;
const int d = 50;
int zoom=20;
BITMAP* buffer;
int step = 0;

//STATES -------

int read_matrix[d][d];   // Read  Matrix
int write_matrix[d][d];  // Write Matrix

//ALLEGRO COLOR -----

int white;
int red;
int black;
int green;
int score;
int yellow;
int blue;

cell snake;
const int EMPTY=-1;
const int FOOD= -2;

void change_cell(int dir_i, int dir_j)
{
	write_matrix[snake.i][snake.j] = EMPTY;
	snake.i += dir_i;
	snake.j += dir_j;
	write_matrix[snake.i][snake.j] = 1;

}

void swap(){
	for (int y = 0; y < d; ++y) {
		for (int x = 0; x < d; ++x) {
			read_matrix[y][x] = write_matrix[y][x];
		}
	}
}

bool move(int dir_i, int dir_j)
{	
	change_cell(dir_i, dir_j);
	swap();
	step++;
	return false;
}

void initGameOfLife()
{
	srand(2);

	for (int y = 0; y < d; ++y) {
		for (int x = 0; x < d; ++x) {
			read_matrix[y][x] = EMPTY;
			write_matrix[y][x] = EMPTY;
		}
	}

	snake.i = 10;
	snake.j = 2;
	read_matrix[snake.i][snake.j] = 1;
	write_matrix[snake.i][snake.j] = 1;

	score = 0;
}

// INIT ALLEGRO
void initAllegro(){
	allegro_init();
	install_keyboard();
	install_mouse();
	set_gfx_mode(GFX_AUTODETECT_WINDOWED, b_screen, h_screen, 0 ,0 );
	buffer = create_bitmap(b_screen,h_screen);
	red    = makecol(255,0,0);
	white  = makecol(255,255,255);
	black  = makecol(0,0,0);
	green  = makecol(0,255,0);
	yellow = makecol(255,255,0);
	blue   = makecol(0,0,255);
}

//DRAW
void drawwithAllegro(){
	for (int y = 0; y < d; ++y) {
		for (int x = 0; x < d; ++x) {
			if(read_matrix[y][x] > 0 && read_matrix[y][x] != EMPTY)
			{
				rectfill(buffer,y*zoom,x*zoom,y*zoom+zoom,x*zoom+zoom,red);
			}
			if(y == snake.i && x == snake.j)
			{
				rectfill(buffer,y*zoom,x*zoom,y*zoom+zoom,x*zoom+zoom,blue);
			}

			switch(read_matrix[y][x]){
			case EMPTY:
				rectfill(buffer,y*zoom,x*zoom,y*zoom+zoom,x*zoom+zoom,white);
				break;

			case FOOD:
				rectfill(buffer,y*zoom,x*zoom,y*zoom+zoom,x*zoom+zoom,green);
				break;
			}
			
		}
	}
	textprintf_ex(buffer, font, 0 ,0, white, black, "score %d step %d", score, step);
	blit(buffer,screen, 0, 0,0,0,b_screen, h_screen);
}


int main() {
	initAllegro();
	initGameOfLife();
	drawwithAllegro();
	while(!key[KEY_ESC]){
		
		if(key[KEY_RIGHT])
		{
			move(1,0);
			std::this_thread::sleep_for(std::chrono::milliseconds(90));

		}
		if(key[KEY_LEFT])
		{
			move(-1,0);
			std::this_thread::sleep_for(std::chrono::milliseconds(90));

		}
		if(key[KEY_UP])
		{
			move(0,-1);
			std::this_thread::sleep_for(std::chrono::milliseconds(90));

		}
		if(key[KEY_DOWN])
		{
			move(0,1);
			std::this_thread::sleep_for(std::chrono::milliseconds(90));
		}

		drawwithAllegro();

		if(key[KEY_S])
		{
			allegro_exit();
			break;
		}
	}
	

	return 0;
}
END_OF_MAIN()
