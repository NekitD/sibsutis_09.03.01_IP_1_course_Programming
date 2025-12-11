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

// const int showTransferDuration = 1500; // в милисекундах
int up;
bool Animation(CircleShape &first, CircleShape &second, CircleShape &Ball, Vector2f initial_first_pos, Vector2f initial_second_pos, Vector2f balls_pos, int updown) // функция перемещения.
{																					
	balls_pos = Ball.getPosition();				// позиция шарика.
	Vector2f first_pos = first.getPosition();	// позиция первого напёрстка.
	Vector2f second_pos = second.getPosition();	// позиция второго напёрстка.
	if (first_pos.x == initial_second_pos.x || second_pos.x == initial_first_pos.x) // Если один из напёрстков достиг начальной позиции второго (движение завершилось) функция возвращает true (зачем - см ниже).
		return true;

	if (balls_pos.x == first_pos.x)
	{												  
		Ball.setPosition(second_pos.x, second_pos.y); 
	}														// Шарику, если он находится в одном из заменяемых напёрстков, сразу задаются координаты начальной позиции другого напёрстка.
	else if (balls_pos.x == second_pos.x)
	{												
		Ball.setPosition(first_pos.x, first_pos.y); 
	}

	int x_difference = ((int)(initial_second_pos.x - initial_first_pos.x) / 6); // расстояние, на которое сдвинутся напёрстки в данном вызове функции = 1/30 расстояния между изначальными позициями напёрстков.
	int y_difference = ((int)(400 - initial_first_pos.y) / 3);;

	first.move(Vector2f(x_difference, 0));	 // Перемещение напёрстков на заданное расстояние.
	second.move(Vector2f(-x_difference, 0)); 
	if(updown){
		if(up > 0){
		first.move(Vector2f(0, y_difference));	 // Перемещение напёрстков на заданное расстояние.
		second.move(Vector2f(0, -y_difference));
		}else{
			first.move(Vector2f(0, -y_difference));	 // Перемещение напёрстков на заданное расстояние.
			second.move(Vector2f(0, y_difference));
		}
	} else {
		if(up > 0){
		first.move(Vector2f(0, -y_difference));	 // Перемещение напёрстков на заданное расстояние.
		second.move(Vector2f(0, y_difference));
		}else{
			first.move(Vector2f(0, y_difference));	 // Перемещение напёрстков на заданное расстояние.
			second.move(Vector2f(0, -y_difference));
		}
	}
	up--;
	return false; // если напёрсток не завершил свой путь, функция возвращает false (зачем - см ниже)
}

int random(int n)
{ 
	return rand() % n;		// функция рандома.
}

void Game_Running()
{
	int x1 = 220, x2 = 520, x3 = 820, y = 300, owner; // Координаты напёрстков и в каком из них будет лежать шарик.
	float waiting = 0;
	bool hidden = false;									// напёрстки опущены.
	bool Choose = false;									// игроку предоставлено выбирать.
	bool gameover = false;									// игра окончена.
	bool Win = false;										// победа.
	bool Lose = false;										// поражение.
	bool transferring = false;								// в данный момент происходит замена.
	int transferCount = 10;									// к-во оставшихся замен.
	CircleShape *transferFirst, *transferSecond;			// напёрстки, которые будут меняться (выбираются случайно).
	Vector2f transferFirstPos, transferSecondPos, ballsPos; // начальные координаты напёрстков, которые будут меняться, координаты шарика.
	int UpDown;

	owner = random(3); 

	RenderWindow Game(sf::VideoMode(1200, 700), "Shell Game"); // создание окна.
	Game.setFramerateLimit(30);
	Clock clock; // переменная для манипуляций со временем.

	Image backImage; // задний фон.
	backImage.loadFromFile("Desk.png");
	Texture backTexture;
	backTexture.loadFromImage(backImage);
	Sprite backSprite;
	backSprite.setTexture(backTexture);
	backSprite.setPosition(0, 0);

	SoundBuffer clickBuffer; // клик мыши.
	clickBuffer.loadFromFile("Flick.wav");
	Sound click(clickBuffer);

	SoundBuffer firstBuffer; // фраза 1.
	firstBuffer.loadFromFile("FirstLine.wav");
	Sound firstLine(firstBuffer);

	SoundBuffer easyBuffer; // фраза 2.
	easyBuffer.loadFromFile("EasyLine.wav");
	Sound easyLine(easyBuffer);

	SoundBuffer mediumBuffer; // фраза 3.
	mediumBuffer.loadFromFile("MediumLine.wav");
	Sound mediumLine(mediumBuffer);

	SoundBuffer hardBuffer; // фраза 4.
	hardBuffer.loadFromFile("HardLine.wav");
	Sound hardLine(hardBuffer);

	SoundBuffer loseBuffer; // фраза при проигрыше.
	loseBuffer.loadFromFile("LoseLine.wav");
	Sound loseLine(loseBuffer);

	SoundBuffer winBuffer; // фраза при выигрыше.
	winBuffer.loadFromFile("WinLine.wav");
	Sound winLine(winBuffer);

	Font font; // шрифт.
	if (!font.loadFromFile("arial.ttf"))
	{
		std::cout << "ERROR. Arial didn't load." << std::endl;
	}

	Text menu; // кнопка Menu.
	menu.setFont(font);
	menu.setCharacterSize(70);
	menu.setFillColor(Color::Black);
	menu.setPosition(1000 - menu.getGlobalBounds().width / 2, 600);
	menu.setString("Menu");

	Text win; // надпись You've won.
	win.setFont(font);
	win.setCharacterSize(100);
	win.setFillColor(Color::Green);
	win.setStyle(Text::Bold);
	win.setPosition(350, 450);
	win.setString("You've won!");

	Text lose; // надпись You've lost.
	lose.setFont(font);
	lose.setCharacterSize(100);
	lose.setFillColor(Color::Red);
	lose.setStyle(Text::Bold);
	lose.setPosition(350, 450);
	lose.setString("You've lost!");

	Text choosing; // надпись Where
	choosing.setFont(font);
	choosing.setCharacterSize(100);
	choosing.setFillColor(Color::Black);
	choosing.setStyle(Text::Bold);
	choosing.setPosition(375, 450);
	choosing.setString("Where?");

	Image Metal; // текстура для шарика.
	Metal.loadFromFile("Metall.png");
	Texture metall;
	metall.loadFromImage(Metal);

	CircleShape Ball; // объект шарик.
	Ball.setRadius(45);
	Ball.setTexture(&metall);
	if (owner == 0)
	{
		Ball.setPosition(x1, y);
	}
	else if (owner == 1)
	{
		Ball.setPosition(x2, y);
	}
	else if (owner == 2)
	{
		Ball.setPosition(x3, y);
	}


	Image Perst; // текстура поднятого напёрстка.
	Perst.loadFromFile("Perst.png");
	Texture perst;
	perst.loadFromImage(Perst);

	RectangleShape Operst1; // аоднятый напёрсток 1.
	Operst1.setSize(Vector2f(120, 130));
	Operst1.setTexture(&perst);
	Operst1.setPosition(x1 - 10, y - 140);

	RectangleShape Operst2; // аоднятый напёрсток 2.
	Operst2.setSize(Vector2f(120, 130));
	Operst2.setTexture(&perst);
	Operst2.setPosition(x2 - 10, y - 140);

	RectangleShape Operst3; // аоднятый напёрсток 3.
	Operst3.setSize(Vector2f(120, 130));
	Operst3.setTexture(&perst);
	Operst3.setPosition(x3 - 10, y - 140);

	Image naperstok; // текстура опущенного напёрстка.
	naperstok.loadFromFile("naperstok.png");
	Texture Naperstok;
	Naperstok.loadFromImage(naperstok);

	CircleShape Perst1; // объект опущенный напёрсток 1.
	Perst1.setRadius(70);
	Perst1.setTexture(&Naperstok);
	Perst1.setPosition(x1, y);

	CircleShape Perst2; // объект опущенный напёрсток 2.
	Perst2.setRadius(70);
	Perst2.setTexture(&Naperstok);
	Perst2.setPosition(x2, y);

	CircleShape Perst3; // объект опущенный напёрсток 3.
	Perst3.setRadius(70);
	Perst3.setTexture(&Naperstok);
	Perst3.setPosition(x3, y);

	bool perstOne = false;
	bool perstTwo = false;
	bool perstThree = false; // переменные, отвечающие за состояние кнопок.
	bool buttonMenu = false;

	switch (random(4))
	{
	case 0:
		firstLine.play();
		break;
	case 1:
		easyLine.play();
		break;
	case 2:
		mediumLine.play();
		break; // случайная фраза в начале игры.
	case 3:
		hardLine.play();
		break;
	}

	click.play(); // звук клика мыши.
	while (Game.isOpen()) // основной цикл Пока окно открыто
	{ 

		float time = clock.getElapsedTime().asMicroseconds();
		clock.restart(); // обновление времени
		time = time / 800;

		Event event; // переменная события.
		while (Game.pollEvent(event)) // Второй основной цикл, считывающий действия внутри окна
		{ 

			if (event.type == Event::Closed)	// окно закрыто.
			{ 
				Game.close();
			}

			if (event.type == Event::MouseMoved) // мышь двинулвсь.
			{ 
				Vector2i pos = Mouse::getPosition(Game);
				perstOne = Perst1.getGlobalBounds().contains(pos.x, pos.y);
				perstTwo = Perst2.getGlobalBounds().contains(pos.x, pos.y);
				perstThree = Perst3.getGlobalBounds().contains(pos.x, pos.y);
				buttonMenu = menu.getGlobalBounds().contains(pos.x, pos.y);
				if (buttonMenu)
				{
					menu.setFillColor(Color::Red);
				}
				else
				{
					menu.setFillColor(Color::Black);
				}
			}

			if (event.type == Event::MouseButtonReleased) // кнопка мыши нажата
			{					
				if (buttonMenu) // если нажата кнопка меню
				{
					Main_Menu();
					Game.close();
				}
				if (perstOne) // если нажат первый перстень
				{ 
					if (Choose) // и разрешён выбор.
					{
						click.play();
						Choose = false;
						hidden = false;
						gameover = true;
						if (owner == 0) // если шарик в этом напёрстке - победа.
						{ 
							Win = true;
							winLine.play();
						}
						else
						{
							Lose = true;
							loseLine.play();
						}
					}
				}
				if (perstTwo) // если нажат второй перстень.
				{ 
					if (Choose)
					{
						click.play();
						Choose = false;
						hidden = false;
						gameover = true;
						if (owner == 1) // если шарик в этом напёрстке - победа.
						{ 
							Win = true;
							winLine.play();
						}
						else
						{
							Lose = true;
							loseLine.play();
						}
					}
				}
				if (perstThree)	// если нажат третий перстень..
				{ 
					if (Choose)
					{
						click.play();
						Choose = false;
						hidden = false;
						gameover = true;
						if (owner == 2) 
						{
							Win = true;
							winLine.play(); // если шарик в этом напёрстке - победа.
						}
						else
						{
							Lose = true;
							loseLine.play();
						}
					}
				}
			}
		}
		Game.clear();		   // очистка окна.
		Game.draw(backSprite); // нарисовать задний фон.
		Game.draw(menu);	   // нарисовать кнопку "Menu".

		waiting += time; // +прошедшее время игры.

		if (waiting > 5000 and waiting < 9000) // если с начал игры прошло определённое время, напёрстки опускаются.
		{ 
			hidden = true;
		}
		if (waiting > 9000 and !Choose and !gameover) // если время перемешек прошло, игроку предоставляется выбор напёрстка.
		{ 
			Choose = true;
		}

		if (hidden && waiting > 6000 && !Choose && !Win && !Lose) // Если пришло время перемешек
		{ 
			if (!transferring && transferCount > 0) // и сейчас не идёт замена, и замен осталось на выволнение больше 0
			{ 
				switch (random(3)) // выбираем один из трёх вариантов замены.
				{ 
				case 0:
					transferFirst = &Perst1;
					transferSecond = &Perst2;
					break;
				case 1:
					transferFirst = &Perst2;
					transferSecond = &Perst3;
					break;
				case 2:
					transferFirst = &Perst1;
					transferSecond = &Perst3;
					break;
				}
				transferFirstPos = transferFirst->getPosition();  // даём координаты напёрстков для замены, которые потом подадим в функцию.
				transferSecondPos = transferSecond->getPosition();
				UpDown = random(2);
				up = 3;
				transferring = true; // замена начала производится, пока она не закончится, не будут начинаться новые..
				transferCount -= 1;	 // количество оставшихся замен уменьшается..
			}
			if (transferCount >= 0)							// если количество оставшихся замен не равно 0.
				transferring = !Animation(*transferFirst, *transferSecond, Ball, transferFirstPos, transferSecondPos, ballsPos, UpDown); // функция перемещения, если движение меняющихся напёрсток закончено, она возвращает true и тогда переменная transferring из-за ! становится равной false (замена закончилась)
		}

		if (Win)
			Game.draw(win);
		if (Lose)
			Game.draw(lose);
		if (!hidden)
		{
			Game.draw(Ball);
			Game.draw(Operst1);
			Game.draw(Operst2);
			Game.draw(Operst3); // рисование объектов в зависимости от условий..
		}
		else
		{
			Game.draw(Perst1);
			Game.draw(Perst2);
			Game.draw(Perst3);
			if (Choose)
				Game.draw(choosing);
		}
		Game.display(); // отображение результата.
	}
}
