#include <stdlib.h>
#include <graphics.h>
#define COLOR(r,g,b) (r|(g<<8)|(b<<16)|15<<24)
#include <math.h>

int fone(int i){
		int y;
		y = pow((i-3),2) ;
		return y ;
	}
	
int main() 
{
 	initwindow(1280,720); 
	setcolor(COLOR(0,255,0)) ;
	moveto(640,360) ;
	lineto(640,0) ;
	lineto(640,720) ;
	moveto(640,360) ;
	lineto(0,360) ;
	lineto(1280,360) ;	
	moveto(640,360) ;
	setcolor(COLOR(255,0,0)) ;
	moveto(643,360) ;
	int x = 640, y = 360, a,b ;
	for (int i = 3; i < 640; i++){
		x += i ;
		y -= fone(i) ;
		lineto(x,y) ;
		x = 640 ;
		y = 360 ;	
	}
	moveto(640,360) ;

	for (int i = 2; i > -640; i--){
		x += i ;
		y -= fone(i) ;
		lineto(x,y) ;
		x = 640 ;
		y = 360 ;	
	}
	for (int j = -640; j <= 640; j++){
		if ((fone(j) == 16) and (j < 0)){
			a = j;
		}
		if ((fone(j) == 16) and (j > 0)){
			b = j;
		}
	}
	moveto(640,344) ;
	lineto(0,344);
	lineto(1280,344);
	outtextxy(20, 320, "f(x) = 16") ;
	outtextxy(670, 110, "f(x) = (x-3)^2") ;
	outtextxy(20, 650, "f(x) = -1") ;
	outtextxy(20, 680, "f(x) = 7 ") ;
	setfillstyle ( 1, 6 ); 
	floodfill (643, 359, COLOR(255, 0, 0));
 	getch() ;
	closegraph() ;                 
}

