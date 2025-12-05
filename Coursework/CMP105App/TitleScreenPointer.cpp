#include "TitleScreenPointer.h"

TitleScreenPointer::TitleScreenPointer()
{
}

TitleScreenPointer::~TitleScreenPointer()
{
}

void TitleScreenPointer::update(float dt)
{
	
}

void TitleScreenPointer::handleInput(float dt, AudioManager* audio) {
	if (input->isPressed(sf::Keyboard::W)) {
		if (this->getPosition() == sf::Vector2f(550, 545)) {
			audio->playSoundbyName("Cursor Movement");
			this->setPosition(550, 345);
		}
		if (this->getPosition() == sf::Vector2f(150, 545)) {
			audio->playSoundbyName("Cursor Movement");
			this->setPosition(150, 345);
		}
	}

	if (input->isPressed(sf::Keyboard::A)) {
		if (this->getPosition() == sf::Vector2f(550, 345)) {
			audio->playSoundbyName("Cursor Movement");
			this->setPosition(150, 345);
		}
		if (this->getPosition() == sf::Vector2f(550, 545)) {
			audio->playSoundbyName("Cursor Movement");
			this->setPosition(150, 545);
		}
	}

	if (input->isPressed(sf::Keyboard::S)) {
		if (this->getPosition() == sf::Vector2f(150, 345)) {
			audio->playSoundbyName("Cursor Movement");
			this->setPosition(150, 545);
		}
		if (this->getPosition() == sf::Vector2f(550, 345)) {
			audio->playSoundbyName("Cursor Movement");
			this->setPosition(550, 545);
		}
	}

	if (input->isPressed(sf::Keyboard::D)) {
		if (this->getPosition() == sf::Vector2f(150, 545)) {
			audio->playSoundbyName("Cursor Movement");
			this->setPosition(550, 545);
		}
		if (this->getPosition() == sf::Vector2f(150, 345)) {
			audio->playSoundbyName("Cursor Movement");
			this->setPosition(550, 345);
		}
	}

	if (input->isPressed(sf::Keyboard::D) && this->getPosition().x == 200) {
		audio->playSoundbyName("Cursor Movement");
		this->setPosition(this->getPosition().x + 400, this->getPosition().y);
	}
	if (input->isPressed(sf::Keyboard::A) && this->getPosition().x == 600) {
		audio->playSoundbyName("Cursor Movement");
		this->setPosition(this->getPosition().x - 400, this->getPosition().y);
	}

	if (input->isPressed(sf::Keyboard::Enter) && this->getPosition().x == 600) {
		this->setPosition(550, 545);
	}
}

