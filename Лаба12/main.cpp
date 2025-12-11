#include <graphics.h>
#include <conio.h>
#include <math.h>
#define N 100
#define M 700


void star(int x, int y, int r, int c){
	setcolor(c) ;
	moveto(x, y) ;
	lineto(x + r, y) ;
	lineto(x - r, y) ;
	moveto(x, y) ;
	lineto(x, y + r) ;
	lineto(x, y - r) ;
	moveto(x, y) ;
	lineto(x + r*3/4, y + r*3/4) ;
	lineto(x - r*3/4, y - r*3/4) ;
	moveto(x, y) ;
	lineto(x - r*3/4, y + r*3/4) ;
	lineto(x + r*3/4, y - r*3/4) ;
	}

int a = 1280, b = 720, x[100], y[100] ;
int main() 
{
	int x[N], y[N], r[N] ;
	initwindow(a, b) ;
	do{
	for(int i = 0; i < N; i++){
		r[i] = rand()%25+5 ;
		x[i] = rand()%(1280 - 0)+0 ;
		y[i] = rand()%(700-0)+0 ;
		star(x[i], y[i], r[i], rand()%15+1) ;
		delay(10) ;
	}
	for(int i = 0; i<N; i++){
		star(x[i], y[i], r[i], 0);
		delay(30) ;
	}
	} while(!kbhit()) ;
	getch() ;
	closegraph() ;	
}
