#include "GameOver.h"

GameOver::GameOver(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	buttonTexture.loadFromFile("gfx/Button.png");
	buttonTexture2.loadFromFile("gfx/Button2.png");
	boxTexture.loadFromFile("gfx/box.png");

	for (int i = 0; i < 2; i++) {
		button[i].setSize(sf::Vector2f(300, 120));
		button[i].setPosition(sf::Vector2f(200 + (500 * i), 500));
		button[i].setTexture(&buttonTexture);
		buttonText[i].setCharacterSize(40);
		buttonText[i].setFont(font1);
		buttonText[i].setFillColor(sf::Color::White);

		button[2 + i].setSize(sf::Vector2f(200, 80));
		button[2 + i].setTexture(&buttonTexture);
		buttonText[2 + i].setCharacterSize(30);
		buttonText[2 + i].setFont(font1);
		buttonText[2 + i].setFillColor(sf::Color::White);
	}

	buttonText[2].setString("Yes");
	buttonText[3].setString("No");


	gameOver.setCharacterSize(80);
	gameOver.setFont(font1);
	gameOver.setFillColor(sf::Color::White);
	gameOver.setString("GAME OVER");

	
	pointerTexture.loadFromFile("gfx/final fantasy pointer.png");

	if (!font1.loadFromFile("font/superstar_memesbruh03.ttf")) {
		std::cout << "Error loading the font. " << std::endl;
	}

	view.setCenter(sf::Vector2f(1200 / 2, 675 / 2));
	view.setSize(sf::Vector2f(1200, 675));
	//To allow this game state to work correctly in any resolution.

	buttonText[0].setString("Restart");
	buttonText[1].setString("Title Screen");

	endPointer.setPosition(sf::Vector2f(100, 540));
	endPointer.setSize(sf::Vector2f(100, 51));
	endPointer.setTexture(&pointerTexture);
	
	box1.setPosition(200, 100);
	box1.setSize(sf::Vector2f(800, 400));
	box1.setTexture(&boxTexture);
	box1.setAlive(false);

	quitText.setCharacterSize(33);
	quitText.setFont(font1);
	quitText.setFillColor(sf::Color::White);
	quitText.setString("Do you want to go back to the Title Screen?");

	audio->addSound("sfx/Game over yeah.flac", "Game Over");

	fade.setSize(sf::Vector2f(1200, 676));
	fade.setPosition(0, -1);
	fade.setFillColor(sf::Color(0, 0, 0, 255));


	background.loadFromFile("gfx/xmbRed.jpeg");
	theme.setSize(sf::Vector2f(1200, 675));
	theme.setPosition(sf::Vector2f(0, -1));
	theme.setTexture(&background);
}

GameOver::~GameOver()
{

}

void GameOver::handleInput(float dt)
{
	if (endPointer.getPosition().x == 100) {
		button[0].setTexture(&buttonTexture2);
		button[2].setTexture(&buttonTexture);
		button[1].setTexture(&buttonTexture);
		button[3].setTexture(&buttonTexture);
		//Highlighting the retry button
	}
	else if (endPointer.getPosition() == sf::Vector2f(600, 540)) {
		button[0].setTexture(&buttonTexture);
		button[2].setTexture(&buttonTexture);
		button[3].setTexture(&buttonTexture);
		button[1].setTexture(&buttonTexture2);
		//Highlighting the no button when asked to go to the title screen
	}
	else if (endPointer.getPosition() == sf::Vector2f(600, 340)) {
		button[0].setTexture(&buttonTexture);
		button[2].setTexture(&buttonTexture);
		button[1].setTexture(&buttonTexture);
		button[3].setTexture(&buttonTexture2);
		//Highlighting the title screen button
	}
	else if (endPointer.getPosition().x == 200) {
		button[2].setTexture(&buttonTexture2);
		button[0].setTexture(&buttonTexture);
		button[1].setTexture(&buttonTexture);
		button[3].setTexture(&buttonTexture);
		//Highlighting the yes button when asked to go to the title screen

	}
	else {
		button[2].setTexture(&buttonTexture);
		button[0].setTexture(&buttonTexture);
		button[1].setTexture(&buttonTexture);
		button[3].setTexture(&buttonTexture);
	}
	if (gamesOver == false) {
		if (endPointer.getPosition() == sf::Vector2f(200, 340) && input->isPressed(sf::Keyboard::Enter)) {
			//If the player chooses to quit to the title screen and selects "Yes"
			audio->playSoundbyName("Cursor Movement");
			gamesOver = true;
			timeBeforeGameScene = clock.getElapsedTime();
		}
		else if (endPointer.getPosition() == sf::Vector2f(100, 540) && input->isPressed(sf::Keyboard::Enter)) {
			//If the player chooses to retry
			audio->playSoundbyName("Cursor Movement");
			gamesOver = true;
			timeBeforeGameScene = clock.getElapsedTime();
		}

		if (endPointer.getPosition() == sf::Vector2f(600, 540) && input->isPressed(sf::Keyboard::Enter)) {
			//If the player chooses to quit to the title screen
			audio->playSoundbyName("Cursor Movement");
			box1.setAlive(true);
			endPointer.setPosition(button[2].getPosition().x - 100, button[2].getPosition().y + (button[2].getLocalBounds().height / 2));
		}
		else if (endPointer.getPosition() == sf::Vector2f(600, 340) && input->isPressed(sf::Keyboard::Enter)) {
			box1.setAlive(false);
		}
	}


}

void GameOver::update(float dt)
{
	currentTime = clock.getElapsedTime();
	//Purpose for this is for transition effects when going to the another game state from this one

	for (int i = 0; i < 2; i++) {
		buttonText[i].setPosition(sf::Vector2f(280 + (455 * i), (button[i].getPosition().y + (buttonText[i].getLocalBounds().height / 0.9))));
	}
	gameOver.setPosition(600 - (gameOver.getLocalBounds().width / 2), 200);
	quitText.setPosition(600 - (quitText.getLocalBounds().width / 2), 200);

	for (int i = 0; i < 2; i++) {
		button[2 + i].setPosition(300 + (400 * i), 300);
		buttonText[2 + i].setPosition(300 + (button[2 + i].getLocalBounds().width / 2) + (400 * i) - (buttonText[2 + i].getLocalBounds().width / 2), 300 + (button[2 + i].getLocalBounds().height / 4));
	}

	


	if (gamesOver == false) {
		//If the game state has just started, there will be a fade in effect.
		if (alphaChannel >= 0) {
			alphaChannel = alphaChannel - (dt * 200);
			fade.setFillColor(sf::Color(0, 0, 0, alphaChannel));
		}

		//the pointing finger will be restricted when the user is transitioning between two game states. (Going to title screen or retrying the game)
		endPointer.setInput(input);
		endPointer.handleInput(dt, audio);
		endPointer.update(dt);
	}

	else {
		//Used for transitioning between two games, (making the fade rectangle go from completely transparent to no transparency)
		if (alphaChannel <= 255) {
			alphaChannel = alphaChannel + (dt * 200);
			fade.setFillColor(sf::Color(0, 0, 0, alphaChannel));
		}


		if (currentTime - timeBeforeGameScene > sf::seconds(2)) {
			//After transition effect is done, the game will go to another game state.
			if (endPointer.getPosition() == sf::Vector2f(200, 340)) {
				gameState->setCurrentState(State::TITLE);
				audio->playMusicbyName("Title Music");
			}
			else if (endPointer.getPosition() == sf::Vector2f(100, 540)) {
				gameState->setCurrentState(State::OVERWORLD);
				audio->playMusicbyName("Overworld Music");
			}
		}
	}

}

void GameOver::render()
{
	beginDraw();
	window->setView(view);
	window->draw(theme);
	for (int i = 0; i < 2; i++) {
		window->draw(button[i]);
		window->draw(buttonText[i]);
	}
	window->draw(gameOver);

	if (box1.isAlive()) {
		window->draw(box1);

		for (int i = 0; i < 2; i++) {
			window->draw(button[2 + i]);
			window->draw(buttonText[2 + i]);
			window->draw(quitText);
		}
	}
	window->draw(endPointer);
	window->draw(fade);
	endDraw();


}

bool GameOver::isGameOver()
{
	return gamesOver;
}

void GameOver::setGameOver(bool gameEnded)
{
	gamesOver = gameEnded;
}
