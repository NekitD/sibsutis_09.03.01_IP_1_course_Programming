#include <iostream>
#include <SFML/Window.hpp>
#include <SFML/OpenGL.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cstring>
#include <ctime>
#include "Menu.h"
#include "GameRun.h"

using namespace sf;


void Main_Menu(){
	RenderWindow window(sf::VideoMode(1200, 700), "Shell Game"); // Создаём окно.
	window.display();
	
	Image menuImage; // фон меню
	menuImage.loadFromFile("Slide1.png"); 
	Texture menuTexture;
	menuTexture.loadFromImage(menuImage);
	Sprite menuSprite;
	menuSprite.setTexture(menuTexture);
	menuSprite.setPosition(0, 0);
	
	
	SoundBuffer clickBuffer; // звук клика мыши.
	clickBuffer.loadFromFile("Flick.wav"); 
	Sound click(clickBuffer);
	
		
	Font font;
	if (!font.loadFromFile("arial.ttf")){ // шрифт.
		std::cout << "ERROR. Arial didn't load." << std::endl;
	}
	Text title; // надпись Naperstki
	title.setFont(font);
	title.setCharacterSize(100);
	title.setFillColor(Color::Yellow);
	title.setStyle(Text::Bold);
	title.setPosition(100, 100);
	title.setString("Naperstki");
	
	Text button_play; // кнопка Play.
	button_play.setFont(font);
	button_play.setCharacterSize(70);
	button_play.setFillColor(Color::White);
	button_play.setPosition(230 - button_play.getGlobalBounds().width / 2, 300);
	button_play.setString("Play");

	
	Text button_exit; // кнопка Exit.
	button_exit.setFont(font);
	button_exit.setCharacterSize(70);
	button_exit.setFillColor(Color::White);
	button_exit.setPosition(230 - button_exit.getGlobalBounds().width / 2, 500);
	button_exit.setString("Exit");
	
	

	bool button_1_stop = false; // логические переменные, отвечающие за состояние кнопок.
	bool button_2_stop = false;

	click.play();
	while (window.isOpen()){ // Основной цикл Пока окно открыто.
		Event event; // перменная события.
		while (window.pollEvent(event)) // Второй основной цикл, сравнение событий.
        {
            if (event.type == Event::Closed){ // окно закрыто.
                window.resetGLStates();
            }
            
            if (event.type == Event::MouseMoved) // мышь двинулась
			{
				Vector2i pos = Mouse::getPosition(window);

				button_1_stop = button_play.getGlobalBounds().contains(pos.x, pos.y); // мышь наведена или нет на кнопку.
				button_2_stop = button_exit.getGlobalBounds().contains(pos.x, pos.y);
				

				if (button_1_stop){	// если наведена, меняем цвет.
					button_play.setFillColor(Color::Red);
				} else {
					button_play.setFillColor(Color::White);
				}
				if (button_2_stop){
					button_exit.setFillColor(Color::Red);
				} else {
					button_exit.setFillColor(Color::White);
				}
				
			}
			
			if (event.type == Event::MouseButtonReleased) // кнопка мыши нажата.
			{
				if (button_1_stop)
				{
					Game_Running(); // если нажат Play, запускаем игру.
					window.close();
				}

				else if (button_2_stop) // Если нажата Exit завершаем программу.
				{
					window.close();
				}
					
        	}
		}
	window.clear(); // очистка окна.
	
	window.draw(menuSprite);
	window.draw(title);		// рисование объектов.
	window.draw(button_play);
	window.draw(button_exit);

	window.display(); // отображение результата.
	}
}
