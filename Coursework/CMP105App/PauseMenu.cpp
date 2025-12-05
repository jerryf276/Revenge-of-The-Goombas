#include "PauseMenu.h"

PauseMenu::PauseMenu(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud) {
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	//Initalise game objects


	paused.setCharacterSize(60);
	paused.setFont(font1);
	paused.setString("PAUSED");
	paused.setFillColor(sf::Color::White);
	
	buttonTexture.loadFromFile("gfx/Button.png");
	buttonTexture2.loadFromFile("gfx/Button2.png");
	pointerTexture.loadFromFile("gfx/final fantasy pointer.png");
	boxTexture.loadFromFile("gfx/box.png");


	box1.setPosition(200, 100);
	box1.setSize(sf::Vector2f(800, 400));
	box1.setTexture(&boxTexture);
	box1.setAlive(false);



	for (int i = 0; i < 4; i++) {
		button[i].setSize(sf::Vector2f(300, 120));
		button[i].setTexture(&buttonTexture);
		buttonText[i].setCharacterSize(40);
		buttonText[i].setFont(font1);
		buttonText[i].setFillColor(sf::Color::White);
	}

	for (int i = 0; i < 2; i++) {
		button[4+i].setSize(sf::Vector2f(200, 80));
		button[4+i].setTexture(&buttonTexture);
		buttonText[4+i].setCharacterSize(30);
		buttonText[4+i].setFont(font1);
		buttonText[4+i].setFillColor(sf::Color::White);
	}
	button[0].setTexture(&buttonTexture2);

	pausePointer.setSize(sf::Vector2f(100, 51));
	pausePointer.setPosition(sf::Vector2f(350, 210));
	pausePointer.setTexture(&pointerTexture);

	buttonText[0].setString("Continue");
	buttonText[1].setString("How to Play");
	buttonText[2].setString("Options");
	buttonText[3].setString("Title Screen");
	buttonText[4].setString("Yes");
	buttonText[5].setString("No");

	quitText.setCharacterSize(33);
	quitText.setFont(font1);
	quitText.setFillColor(sf::Color::White);
	quitText.setString("Do you want to go back to the Title Screen? \n          (All progress will be lost!)");

	if (!font1.loadFromFile("font/superstar_memesbruh03.ttf")) {
		std::cout << "Error loading the font. " << std::endl;
	}

	view.setCenter(sf::Vector2f(1200 / 2, 675 / 2));
	view.setSize(sf::Vector2f(1200, 675));


	fade.setSize(sf::Vector2f(1200, 676));
	fade.setPosition(0, -1);
	fade.setFillColor(sf::Color(0, 0, 0, 0));
	//Used for fade in and fade out transitions

	background.loadFromFile("gfx/xmb.png");
	theme.setSize(sf::Vector2f(1200, 676));
	theme.setPosition(sf::Vector2f(0, -1));
	theme.setTexture(&background);
}


PauseMenu::~PauseMenu() {

}


void PauseMenu::handleInput(float dt) {

	if (gameOver == false) {
		//This will only work when it's not the transition between the pause menu and the title screen

		if (pausePointer.getPosition() == sf::Vector2f(350, 210) && input->isPressed(sf::Keyboard::Enter)) {
			//Unpausing the game
			audio->playSoundbyName("Cursor Movement");
			gameState->setCurrentState(State::OVERWORLD);
		}

		if (pausePointer.getPosition() == sf::Vector2f(350, 340) && input->isPressed(sf::Keyboard::Enter)) {
			//Going to how to play game state
			audio->playSoundbyName("Cursor Movement");
			gameState->setCurrentState(State::TUTORIAL);
		}

		if (pausePointer.getPosition() == sf::Vector2f(350, 470) && input->isPressed(sf::Keyboard::Enter)) {
			//Going to options game state
			audio->playSoundbyName("Cursor Movement");
			gameState->setCurrentState(State::OPTIONS);
		}

		if (input->isPressed(sf::Keyboard::Escape)) {
			//Unpausing the game
			gameState->setCurrentState(State::OVERWORLD);
		}

		if (pausePointer.getPosition() == sf::Vector2f(200, 340) && input->isPressed(sf::Keyboard::Enter)) {
			//Selecting the "title screen" option, then "yes" and activating the transition effect
			audio->playSoundbyName("Cursor Movement");
			fadingTime = clock.getElapsedTime();
			audio->stopAllMusic();
			gameOver = true;
		}

		if (pausePointer.getPosition().y == button[3].getPosition().y + 60 && input->isPressed(sf::Keyboard::Enter)) {
			//Selecting the "title screen" option
			audio->playSoundbyName("Cursor Movement");
			box1.setAlive(true);
			pausePointer.setPosition(button[4].getPosition().x - 100, button[4].getPosition().y + (button[4].getLocalBounds().height / 2));
		}

		if (pausePointer.getPosition().x == 600 && input->isPressed(sf::Keyboard::Enter)) {
			//Selecting the "quit" option, and then "no"
			box1.setAlive(false);
		}
	}
}

void PauseMenu::update(float dt) {

	currentTime = clock.getElapsedTime();
	//This will be used for the transition between selecting yes after selecting "title screen" and going to the title screen game state.

	paused.setPosition(600 - (paused.getLocalBounds().width / 2), (50 - (paused.getLocalBounds().height / 2)));
	quitText.setPosition(600 - (quitText.getLocalBounds().width / 2), 200);
	for (int i = 0; i < 4; i++) {
		button[i].setPosition(sf::Vector2f(600 - (button[i].getLocalBounds().width / 2), 150 + (130 * i)));
		buttonText[i].setPosition(sf::Vector2f(600 - (buttonText[i].getLocalBounds().width / 2), (200 - buttonText[i].getLocalBounds().height) + (130 * i)));
	}


	for (int i = 0; i < 2; i++) {
		button[4 + i].setPosition(300 + (400*i), 300);
		buttonText[4 + i].setPosition(300 + (button[4+i].getLocalBounds().width / 2) + (400 * i) - (buttonText[4+i].getLocalBounds().width / 2), 300 + (button[4+i].getLocalBounds().height / 4));
	}

	if (gameOver == false) {
		//You will not be able to move the pointer if you have chosen the "title screen" button
		pausePointer.setInput(input);
		pausePointer.handleInput(dt, audio);
		pausePointer.update(dt);
	}
	else {
		if (alphaChannel <= 255) {
			//Fading out of the pause menu when selecting "title screen" and then "yes"
			alphaChannel = alphaChannel + (dt * 200);
			fade.setFillColor(sf::Color(0, 0, 0, static_cast<int>(alphaChannel)));
		}
		if (pausePointer.getPosition() == sf::Vector2f(200, 340) && currentTime - fadingTime > sf::seconds(2)) {
			//After the fading out is done, the game will return to the title screen
			gameState->setCurrentState(State::TITLE);
			audio->playMusicbyName("Title Music");
		}
	}

	if (pausePointer.getPosition() == sf::Vector2f(200, 340)) {
		//Highlighting the yes button for the quit warning
		button[4].setTexture(&buttonTexture2);
		button[5].setTexture(&buttonTexture);
	}
	else {
		//Highlighting the no button for the quit warning
		button[4].setTexture(&buttonTexture);
		button[5].setTexture(&buttonTexture2);
	}


	for (int i = 0; i < 4; i++) {
		if (pausePointer.getPosition().y == button[i].getPosition().y + 60) {
			button[i].setTexture(&buttonTexture2);
			//When the finger pointer is pointing towards that button, the button will highlight
		}
		else {
			button[i].setTexture(&buttonTexture);
			//Otherwise, the button will not highlight
		}
	}
	

}


void PauseMenu::render() {
	beginDraw();
	window->setView(view);
	window->draw(theme);
	window->draw(paused);
	for (int i = 0; i < 4; i++) {
		window->draw(button[i]);
		window->draw(buttonText[i]);
	}

	if (box1.isAlive()) {
		window->draw(box1);
		window->draw(quitText);
		for (int i = 0; i < 2; i++) {
			window->draw(button[4 + i]);
			window->draw(buttonText[4 + i]);
		}
	}
	window->draw(pausePointer);
	window->draw(fade);
	endDraw();
}


bool PauseMenu::isGameOver()
{
	return gameOver;
}

void PauseMenu::setGameOver(bool gameEnded)
{
	gameOver = gameEnded;
}