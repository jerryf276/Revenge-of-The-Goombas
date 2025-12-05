#include "TitleScreen.h"

TitleScreen::TitleScreen(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud) {
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	view.setCenter(sf::Vector2f(window->getSize().x / 2, window->getSize().y / 2));
	view.setSize(sf::Vector2f(window->getSize()));
	//To allow the title screen to work properly in any resolution.

	buttonTexture.loadFromFile("gfx/Button.png");
	buttonTexture2.loadFromFile("gfx/Button2.png");
	pointerTexture.loadFromFile("gfx/final fantasy pointer.png");
	boxTexture.loadFromFile("gfx/box2.png");
	enterTexture.loadFromFile("gfx/EnterKey.png");
	wasdTexture.loadFromFile("gfx/WasdKey.png");

	for (int i = 0; i < 4; i++) {
		button[i].setSize(sf::Vector2f(300, 120));
		button[i].setTexture(&buttonTexture);
		buttonText[i].setCharacterSize(40);
		buttonText[i].setFont(font1);
		buttonText[i].setFillColor(sf::Color::White);
	}

	for (int i = 0; i < 2; i++) {
		button[4 + i].setSize(sf::Vector2f(200, 80));
		button[4 + i].setTexture(&buttonTexture);
		buttonText[4 + i].setCharacterSize(30);
		buttonText[4 + i].setFont(font1);
		buttonText[4 + i].setFillColor(sf::Color::White);
	}

	button[0].setPosition(250, 300);
	button[1].setPosition(650, 300);
	button[2].setPosition(250, 500);
	button[3].setPosition(650, 500);

	titleScreenPointer.setSize(sf::Vector2f(100, 51));
	titleScreenPointer.setPosition(sf::Vector2f(150, 345));
	titleScreenPointer.setTexture(&pointerTexture);

	buttonText[0].setString("Start");
	buttonText[1].setString("How to Play");
	buttonText[2].setString("Options");
	buttonText[3].setString("Quit");
	buttonText[4].setString("Yes");
	buttonText[5].setString("No");

	if (!font1.loadFromFile("font/superstar_memesbruh03.ttf")) {
		std::cout << "Error loading the font. " << std::endl;
	}


	box1.setPosition(200, 100);
	box1.setSize(sf::Vector2f(800, 400));
	box1.setTexture(&boxTexture);
	box1.setAlive(false);

	quitText.setCharacterSize(40);
	quitText.setFont(font1);
	quitText.setFillColor(sf::Color::White);
	quitText.setString("Do you really want to Quit?");

	audio->addSound("sfx/Final Fantasy 7 - Cursor Sound.flac", "Cursor Movement");
	audio->addSound("sfx/FF7 - Cursor Back.flac", "Cursor Back");
	audio->addMusic("sfx/Title Screen.flac", "Title Music");

	audio->playMusicbyName("Title Music");

	bannerTexture.loadFromFile("gfx/Game logo.png");

	banner.setTexture(&bannerTexture);
	banner.setSize(sf::Vector2f(1000, 210));
	banner.setPosition(sf::Vector2f(100, 40));


	fade.setSize(sf::Vector2f(1200, 676));
	fade.setPosition(0, -1);
	fade.setFillColor(sf::Color(0, 0, 0, 255));
	//Used for fade in and fade out transitions

	timeBeforeGameScene = sf::seconds(0);

	background.loadFromFile("gfx/xmb.png");
	theme.setSize(sf::Vector2f(1200, 676));
	theme.setPosition(sf::Vector2f(0, -1));
	theme.setTexture(&background);


	wasdKey.setSize(sf::Vector2f(230, 141));
	wasdKey.setTexture(&wasdTexture);
	wasdKey.setPosition(sf::Vector2f(960, 300));

	enterKey.setSize(sf::Vector2f(160, 150));
	enterKey.setTexture(&enterTexture);
	enterKey.setPosition(sf::Vector2f(990, 450));
}


TitleScreen::~TitleScreen() {

}

void TitleScreen::handleInput(float dt) {
	
	if (gameStarted == false){
		if (titleScreenPointer.getPosition() == sf::Vector2f(200, 340) && input->isPressed(sf::Keyboard::Enter)) {
			window->close();
			//Selecting "quit" on the title screen and then choosing "yes"
		}

		if (titleScreenPointer.getPosition() == sf::Vector2f(150, 345) && input->isPressed(sf::Keyboard::Enter)) {
			audio->playSoundbyName("Cursor Movement");
			gameStarted = true;
			//Selecting start on the title screen
		}

		if (titleScreenPointer.getPosition() == sf::Vector2f(550, 345) && input->isPressed(sf::Keyboard::Enter)) {
			audio->playSoundbyName("Cursor Movement");
			gameState->setCurrentState(State::TUTORIAL);
			//Selecting how to play on the title screen
		}

		if (titleScreenPointer.getPosition() == sf::Vector2f(150, 545) && input->isPressed(sf::Keyboard::Enter)) {
			audio->playSoundbyName("Cursor Movement");
			gameState->setCurrentState(State::OPTIONS);
			//Selecting "Options" on the title screen
		}

		if (titleScreenPointer.getPosition() == sf::Vector2f(550, 545) && input->isPressed(sf::Keyboard::Enter)) {
			audio->playSoundbyName("Cursor Movement");
			box1.setAlive(true);
			titleScreenPointer.setPosition(button[4].getPosition().x - 100, button[4].getPosition().y + (button[4].getLocalBounds().height / 2));
			//Selecting "quit" on the title screen
		}

		if (titleScreenPointer.getPosition().x == 600 && input->isPressed(sf::Keyboard::Enter)) {
			audio->playSoundbyName("Cursor Back");
			box1.setAlive(false);
			//Selecting "quit" on the title screen and then selecting "no"
		}
	}
}


void TitleScreen::update(float dt) {

	currentTime = clock.getElapsedTime();
	//This is used for fading out of the title screen.


	if (gameStarted == false) {
		titleScreenPointer.setInput(input);
		titleScreenPointer.handleInput(dt, audio);
		titleScreenPointer.update(dt);
		//When the player selects start, this will stop the pointing finger from moving as they have already selected an option, therefore they shouldn't need any control at this point.
	}

	if (titleScreenPointer.getPosition() == sf::Vector2f(150, 345)) {
		button[0].setTexture(&buttonTexture2);
		//Highlighting the start button when the pointing finger is pointing towards it
	}
	else {
		button[0].setTexture(&buttonTexture);
	}
	if (titleScreenPointer.getPosition() == sf::Vector2f(550, 345)) {
		button[1].setTexture(&buttonTexture2);
		//Highlighting the how to play button when the pointing finger is pointing towards it
	}
	else {
		button[1].setTexture(&buttonTexture);
	}
	if (titleScreenPointer.getPosition() == sf::Vector2f(150, 545)) {
		button[2].setTexture(&buttonTexture2);
		//Highlighting the options button when the pointing finger is pointing towards it
	}
	else {
		button[2].setTexture(&buttonTexture);
	}
	if (titleScreenPointer.getPosition() == sf::Vector2f(550, 545)) {
		//Highlighting the quit button when the pointing finger is pointing towards it
		button[3].setTexture(&buttonTexture2);
	}
	else {
		button[3].setTexture(&buttonTexture);
	}
	buttonText[0].setPosition(sf::Vector2f(400 - (buttonText[0].getLocalBounds().width / 2), (350 - buttonText[0].getLocalBounds().height)));
	buttonText[1].setPosition(sf::Vector2f(800 - (buttonText[1].getLocalBounds().width / 2), (350 - buttonText[1].getLocalBounds().height)));
	buttonText[2].setPosition(sf::Vector2f(400 - (buttonText[2].getLocalBounds().width / 2), (550 - buttonText[2].getLocalBounds().height)));
	buttonText[3].setPosition(sf::Vector2f(800 - (buttonText[3].getLocalBounds().width / 2), (550 - buttonText[3].getLocalBounds().height)));

	quitText.setPosition(600 - (quitText.getLocalBounds().width / 2), 200);

	for (int i = 0; i < 2; i++) {
		button[4 + i].setPosition(300 + (400 * i), 300);
		buttonText[4 + i].setPosition(300 + (button[4 + i].getLocalBounds().width / 2) + (400 * i) - (buttonText[4 + i].getLocalBounds().width / 2), 300 + (button[4 + i].getLocalBounds().height / 4));
	}

	if (titleScreenPointer.getPosition() == sf::Vector2f(200, 340)) {
		//Highlighting the yes button on the quit warning when the pointing finger is pointing towards it
		button[4].setTexture(&buttonTexture2);
		button[5].setTexture(&buttonTexture);
	}
	else {
		//Highlighting the no button on the quit warning when the pointing finger is pointing towards it
		button[4].setTexture(&buttonTexture);
		button[5].setTexture(&buttonTexture2);
	}


	if (gameStarted == true && timeBeforeGameScene == sf::seconds(0)) {
		//Selecting the start button, which begins the fade out effect.
		timeBeforeGameScene = clock.getElapsedTime();
		audio->stopAllMusic();
	}
	if (gameStarted == true) {
		//Fading out of the title screen
		if (alphaChannel <= 255) {
			alphaChannel = alphaChannel + (dt * 200);
			fade.setFillColor(sf::Color(0, 0, 0, static_cast<int>(alphaChannel)));
		}
	}
	else {
		if (alphaChannel >= 0) {
			//Fading into the title screen when quitting the main game. (Whether that's from the pause menu or an ending screen
			alphaChannel = alphaChannel - (dt * 200);
			fade.setFillColor(sf::Color(0, 0, 0, static_cast<int>(alphaChannel)));
		}
	}

	if (timeBeforeGameScene != sf::seconds(0) && currentTime - timeBeforeGameScene > sf::seconds(2)) {
		//Going into the overworld after selecting start and seeing the fade out effect.
		gameStarted = false;
		timeBeforeGameScene = sf::seconds(0);
		gameState->setCurrentState(State::OVERWORLD);
		audio->playMusicbyName("Overworld Music");
	}
}

void TitleScreen::render() {
	beginDraw();
	window->setView(view);
	window->draw(theme);
	window->draw(banner);
	window->draw(wasdKey);
	window->draw(enterKey);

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

	window->draw(titleScreenPointer);
	window->draw(fade);

	endDraw();
}
