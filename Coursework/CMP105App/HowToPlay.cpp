#include "HowToPlay.h"

HowToPlay::HowToPlay(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	//Initialise Game Objects
	buttonTexture.loadFromFile("gfx/Button2.png");
	pointerTexture.loadFromFile("gfx/final fantasy pointer.png");
	enterTexture.loadFromFile("gfx/EnterKey.png");
	escapeTexture.loadFromFile("gfx/EscapeKey.png");
	wasdTexture.loadFromFile("gfx/WasdKey.png");

	button.setSize(sf::Vector2f(300, 120));
	button.setTexture(&buttonTexture);

	header.setCharacterSize(60);
	header.setFont(font1);
	header.setString("HOW TO PLAY");
	header.setFillColor(sf::Color::White);





	for (int i = 0; i < 2; i++) {
		subheaderText[i].setCharacterSize(50);
		subheaderText[i].setFont(font1);
		subheaderText[i].setFillColor(sf::Color::White);

		wasdKey[i].setSize(sf::Vector2f(130, 80));
		wasdKey[i].setTexture(&wasdTexture);

		enterKey[i].setSize(sf::Vector2f(96, 90));
		enterKey[i].setTexture(&enterTexture);


		goalText[i].setCharacterSize(50);
		goalText[i].setFont(font1);
		goalText[i].setString("GOAL:");
		goalText[i].setOutlineColor(sf::Color::Black);
		goalText[i].setOutlineThickness(2.5);
		goalText[i].setFillColor(sf::Color(219, 219, 219));

		escapeKey[i].setSize(sf::Vector2f(63, 72));
		escapeKey[i].setTexture(&escapeTexture);
	}

	for (int i = 0; i < 8; i++) {
		tutorialText[i].setCharacterSize(26);
		tutorialText[i].setFont(font1);
		tutorialText[i].setFillColor(sf::Color::White);
	}

	subheaderText[0].setString("OVERWORLD");
	subheaderText[1].setString("BATTLE");

	tutorialText[0].setString("Move player");
	tutorialText[1].setString("Interact");
	tutorialText[2].setString("Pauses the game");
	tutorialText[3].setString("Wipe out the King Goomba!");
	tutorialText[4].setString("Move through options");
	tutorialText[5].setString("Confirm");
	tutorialText[6].setString("Go back");
	tutorialText[7].setString("Get the enemy's health to 0!");

	//0-3 are for overworlod, 4-7 are for battle




	buttonText.setCharacterSize(40);
	buttonText.setFont(font1);
	buttonText.setFillColor(sf::Color::White);
	buttonText.setString("Back");

	if (!font1.loadFromFile("font/superstar_memesbruh03.ttf")) {
		std::cout << "Error loading the font. " << std::endl;
	}

	tutorialPointer.setSize(sf::Vector2f(100, 51));
	tutorialPointer.setPosition(sf::Vector2f(350, 573));
	tutorialPointer.setTexture(&pointerTexture);



	view.setCenter(sf::Vector2f(window->getSize().x / 2, window->getSize().y / 2));
	view.setSize(sf::Vector2f(window->getSize()));
	//To allow this game state to be seen correctly in any resolution.

	background.loadFromFile("gfx/xmb.png");
	theme.setSize(sf::Vector2f(1200, 676));
	theme.setPosition(sf::Vector2f(0, -1));
	theme.setTexture(&background);
}

HowToPlay::~HowToPlay()
{

}

void HowToPlay::handleInput(float dt)
{
	if (input->isPressed(sf::Keyboard::Enter)) {
		audio->playSoundbyName("Cursor Back");
		gameState->setCurrentState(State::DECIDER);
		//Change this later once you know game states.
	}
}

void HowToPlay::update(float dt)
{
	button.setPosition(sf::Vector2f(600 - (button.getLocalBounds().width / 2), 525));
	header.setPosition(600 - (header.getLocalBounds().width / 2), (25 - (header.getLocalBounds().height / 2)));
	buttonText.setPosition(sf::Vector2f(600 - (buttonText.getLocalBounds().width / 2), 555));
	

	for (int i = 0; i < 2; i++) {
		wasdKey[i].setPosition(sf::Vector2f(65 - (wasdKey[i].getLocalBounds().width / 2) + (650 * i), 175));
		enterKey[i].setPosition(sf::Vector2f(65 - (enterKey[i].getLocalBounds().width / 2) + (650 * i), 275));
		subheaderText[i].setPosition(sf::Vector2f(250 + (650 * i) - (subheaderText[i].getLocalBounds().width / 2), (125 - (header.getLocalBounds().height / 2))));
		goalText[i].setPosition(sf::Vector2f(65 + (650 * i) - (goalText[i].getLocalBounds().width / 2), 450));
		escapeKey[i].setPosition(sf::Vector2f(65 + (650 * i) - (escapeKey[i].getLocalBounds().width / 2), 375));
	}

	for (int i = 0; i < 4; i++) {
		if (i < 3) {
			tutorialText[i].setPosition(sf::Vector2f(150, 200 + (100 * i)));
		}
		else {
			tutorialText[i].setPosition(sf::Vector2f(150, 182 - ((goalText[0].getLocalBounds().height / 2)) + (100 * i)));
		}
	}

	for (int i = 0; i < 4; i++) {
		if (i < 3) {
			tutorialText[4 + i].setPosition(sf::Vector2f(800, 200 + (100 * i)));
		}
		else {
			tutorialText[4 + i].setPosition(sf::Vector2f(800, 182 - ((goalText[0].getLocalBounds().height / 2)) + (100 * i)));
		}
	}

}

void HowToPlay::render()
{
	beginDraw();
	window->setView(view);
	window->draw(theme);
	window->draw(button);
	window->draw(header);
	window->draw(buttonText);
	window->draw(tutorialPointer);

	for (int i = 0; i < 2; i++) {
		window->draw(subheaderText[i]);
		window->draw(wasdKey[i]);
		window->draw(enterKey[i]);
		window->draw(goalText[i]);
		window->draw(escapeKey[i]);
	}

	for (int i = 0; i < 8; i++) {
		window->draw(tutorialText[i]);
	}

	endDraw();
}
