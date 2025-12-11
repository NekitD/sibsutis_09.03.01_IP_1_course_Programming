#include <iostream>
#include <SFML/Window.hpp>
#include <SFML/OpenGL.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cstring>
#include <ctime>
#include "Menu.h"

using namespace sf;


int main(){
	
	Music music;
	music.openFromFile("forum-ostrovok [music].wav");
	music.play();
	
	Main_Menu();
	return 0;
}
