#include "OptionsMenu.h"

OptionsMenu::OptionsMenu(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	//Initialise Game Objects
	header.setCharacterSize(60);
	header.setFont(font1);
	header.setString("OPTIONS");
	header.setFillColor(sf::Color::White);

	buttonTexture1.loadFromFile("gfx/Button3.png");
	buttonTexture2.loadFromFile("gfx/Button4.png");
	buttonTexture3.loadFromFile("gfx/Button.png");
	buttonTexture4.loadFromFile("gfx/Button2.png");
	buttonTexture5.loadFromFile("gfx/Button5.png");
	cross.loadFromFile("gfx/cross.png");
	tick.loadFromFile("gfx/tick.png");
	pointerTexture.loadFromFile("gfx/final fantasy pointer (flipped).png");

	fullScreenIndicator.setPosition(sf::Vector2f(560, 385));
	fullScreenIndicator.setSize(sf::Vector2f(80, 80));
	fullScreenIndicator.setTexture(&cross);

	buttonText.setCharacterSize(40);
	buttonText.setFont(font1);
	buttonText.setFillColor(sf::Color::White);

	if (!font1.loadFromFile("font/superstar_memesbruh03.ttf")) {
		std::cout << "Error loading the font. " << std::endl;
	}

	view.setCenter(sf::Vector2f(window->getSize().x / 2, window->getSize().y / 2));
	view.setSize(sf::Vector2f(window->getSize()));

	for (int i = 0; i < 5; i++) {
		button[i].setSize(sf::Vector2f(100, 100));
		button[i].setTexture(&buttonTexture1);
	}

	for (int i = 0; i < 3; i++) {
		options[i].setCharacterSize(40);
		options[i].setFont(font1);
		options[i].setFillColor(sf::Color::White);
		options[i].setPosition(sf::Vector2f(250, 145 + (125 * i)));
	}

	options[0].setString("Music Volume");
	options[1].setString("SFX Volume");
	options[2].setString("Fullscreen");

	optionsPointer.setSize(sf::Vector2f(100, 51));
	optionsPointer.setPosition(sf::Vector2f(850, 163));
	optionsPointer.setTexture(&pointerTexture);

	currentNumber[0] = audio->getMusic()->getVolume();

	for (int i = 0; i < 2; i++) {
		plus[i].setCharacterSize(150);
		plus[i].setFont(font1);
		plus[i].setString("+");
		plus[i].setFillColor(sf::Color::White);
		plus[i].setPosition(sf::Vector2f(772.5, (62.5 + (125 * i))));

		minus[i].setCharacterSize(150);
		minus[i].setFont(font1);
		minus[i].setString("-");
		minus[i].setFillColor(sf::Color::White);
		minus[i].setPosition(sf::Vector2f(572.5, (62.5 + (125 * i))));

		currentNumber[1] = 100;
		currentNumberString[i] = std::to_string(currentNumber[i]);

		currentNumberText[i].setString(currentNumberString[i]);
		currentNumberText[i].setPosition(975, 145 + (125 * i));
		currentNumberText[i].setCharacterSize(40);
		currentNumberText[i].setFont(font1);
		currentNumberText[i].setFillColor(sf::Color::White);
	}

	button[5].setSize(sf::Vector2f(300, 120));
	button[5].setTexture(&buttonTexture3);

	button[0].setPosition(550, 125);
	button[1].setPosition(550, 250);
	button[2].setPosition(750, 125);
	button[3].setPosition(750, 250);
	button[4].setPosition(550, 375);


	buttonText.setString("Back");

	audio->addSound("sfx/FF7 - Cursor Wrong.flac", "Invalid Option");
	

	background.loadFromFile("gfx/xmb.png");
	theme.setSize(sf::Vector2f(1200, 676));
	theme.setPosition(sf::Vector2f(0, -1));
	theme.setTexture(&background);
}

OptionsMenu::~OptionsMenu()
{

}

void OptionsMenu::handleInput(float dt)
{
	if (optionsPointer.getPosition() == sf::Vector2f(650, 163) && input->isPressed(sf::Keyboard::Enter)) {
		if (currentNumber[0] > 0) {
			currentNumber[0]--;
			audio->setMusicVolume(currentNumber[0]);
		}
		else {
			//If the music is under 0, the user cannot go below that.
			audio->playSoundbyName("Invalid Option");
		}
	}
	else if (optionsPointer.getPosition() == sf::Vector2f(850, 163) && input->isPressed(sf::Keyboard::Enter)) {
		if (currentNumber[0] < 100) {
			currentNumber[0]++;
			audio->setMusicVolume(currentNumber[0]);
		}
		else {
			//If the music is above 100, the user cannot go beyond that
			audio->playSoundbyName("Invalid Option");
		}
	}
	else if (optionsPointer.getPosition() == sf::Vector2f(650, 288) && input->isPressed(sf::Keyboard::Enter)) {
		if (currentNumber[1] > 0) {
			currentNumber[1]--;
			audio->playSoundbyName("Cursor Movement");
			audio->setSFXVolume(currentNumber[1]);
			//If the audio is under 0, the user cannot go below that.
		}
	}
	else if (optionsPointer.getPosition() == sf::Vector2f(850, 288) && input->isPressed(sf::Keyboard::Enter)) {
		if (currentNumber[1] < 100) {
			currentNumber[1]++;
			audio->playSoundbyName("Cursor Movement");
			audio->setSFXVolume(currentNumber[1]);
		}
		else {
			//If the audio is under 0, the user cannot go below that.
			audio->playSoundbyName("Invalid Option");
		}
	}

	if (optionsPointer.getPosition() == sf::Vector2f(650, 413) && input->isPressed(sf::Keyboard::Enter)) {
		if (fullScreenIndicator.getTexture() == &cross) {
			//Enabling fullscreen
			audio->playSoundbyName("Cursor Movement");
			fullScreenIndicator.setTexture(&tick);
			window->close();
			window->create(sf::VideoMode(1200, 675), "Revenge of the Goombas", sf::Style::Fullscreen);
		}
		else {
			//Disabling fullscreen
			audio->playSoundbyName("Cursor Movement");
			fullScreenIndicator.setTexture(&cross);
			window->create(sf::VideoMode(1200, 675), "Revenge of the Goombas");
		}
	}


	if (optionsPointer.getPosition() == sf::Vector2f(750, 573) && input->isPressed(sf::Keyboard::Enter)) {
		audio->playSoundbyName("Cursor Back");
		gameState->setCurrentState(State::DECIDER);
		//The user quitting the options menu and going back to either the pause screen or the title screen. (Depending on the game state they were on previously.)
	}

}

void OptionsMenu::update(float dt)
{
	button[5].setPosition(sf::Vector2f(600 - (button[5].getLocalBounds().width / 2), 525));
	buttonText.setPosition(sf::Vector2f(600 - (buttonText.getLocalBounds().width / 2), 555));
	header.setPosition(600 - (header.getLocalBounds().width / 2), (50 - (header.getLocalBounds().height / 2)));

	for (int i = 0; i < 2; i++) {
		currentNumberString[i] = std::to_string(currentNumber[i]);
		//The text for the current volume and sfx number
		currentNumberText[i].setString(currentNumberString[i]);
	}

	optionsPointer.setInput(input);
	optionsPointer.handleInput(dt, audio);
	optionsPointer.update(dt);

	for (int i = 0; i < 5; i++) {
		if (optionsPointer.getPosition().x == 650) {
			if (optionsPointer.getPosition().y == 163) {
				button[i].setTexture(&buttonTexture1);
				button[0].setTexture(&buttonTexture2);
				button[5].setTexture(&buttonTexture3);
				//Highlighting the "-" button for the music volume
			}
			else {
				button[i].setTexture(&buttonTexture1);
			}
			if (optionsPointer.getPosition().y == 288) {
				button[i].setTexture(&buttonTexture1);
				button[1].setTexture(&buttonTexture2);
				button[5].setTexture(&buttonTexture3);
				//Highlighting the "-" button for the sfx volume
			}
			else {
				button[i].setTexture(&buttonTexture1);
			}
		}

		if (optionsPointer.getPosition().x == 850) {
			if (optionsPointer.getPosition().y == 163) {
				button[i].setTexture(&buttonTexture1);
				button[2].setTexture(&buttonTexture2);
				button[5].setTexture(&buttonTexture3);
				//Highlighting the "+" button for the music volume
			}
			else {
				button[i].setTexture(&buttonTexture1);
			}
			if (optionsPointer.getPosition().y == 288) {
				button[i].setTexture(&buttonTexture1);
				button[3].setTexture(&buttonTexture2);
				button[5].setTexture(&buttonTexture3);
				//Highlighting the "+" button for the sfx volume
			}
			else {
				button[i].setTexture(&buttonTexture1);
			}
		}
		if (optionsPointer.getPosition().y == 413) {
			button[i].setTexture(&buttonTexture1);
			button[4].setTexture(&buttonTexture2);
			button[5].setTexture(&buttonTexture3);
			//Highlighting the fullscreen button
		}
	}


	if (optionsPointer.getPosition().x == 750 && optionsPointer.getPosition().y == 573) {
		button[5].setTexture(&buttonTexture4);
		for (int i = 0; i < 5; i++) {
			button[i].setTexture(&buttonTexture1);
			//Highlighting the "back" button at the bottom
		}

	}

}

void OptionsMenu::render()
{
	beginDraw();
	window->setView(view);
	window->draw(theme);
	for (int i = 0; i < 6; i++) {
		window->draw(button[i]);
	}

	for (int i = 0; i < 2; i++) {
		window->draw(plus[i]);
		window->draw(minus[i]);
		window->draw(currentNumberText[i]);
	}
	for (int i = 0; i < 3; i++) {
		window->draw(options[i]);
	}
	window->draw(buttonText);
	window->setView(view);
	window->draw(header);
	window->draw(optionsPointer);
	window->draw(fullScreenIndicator);

	endDraw();
}
