#include "EndPointer.h"

EndPointer::EndPointer()
{

}

EndPointer::~EndPointer()
{

}

void EndPointer::update(float dt)
{

}

void EndPointer::handleInput(float, AudioManager* audio)
{

	if (input->isPressed(sf::Keyboard::D) && this->getPosition().x == 100) {
		//Moving to the "Title screen" button
		audio->playSoundbyName("Cursor Movement");
		this->setPosition(this->getPosition().x + 500, this->getPosition().y);
	}
	else if (input->isPressed(sf::Keyboard::A) && this->getPosition() == sf::Vector2f(600, 540)) {
		audio->playSoundbyName("Cursor Movement");
		this->setPosition(this->getPosition().x - 500, this->getPosition().y);
		//Moving to the "Retry" button
	}
	else if (input->isPressed(sf::Keyboard::D) && this->getPosition().x == 200) {
		//Moving to the "No" button after pressing the title screen button
		audio->playSoundbyName("Cursor Movement");
		this->setPosition(this->getPosition().x + 400, this->getPosition().y);
	}
	else if (input->isPressed(sf::Keyboard::A) && this->getPosition() == sf::Vector2f(600, 340)) {
		//Moving to the "yes" button after pressing the title screen button
		audio->playSoundbyName("Cursor Movement");
		this->setPosition(this->getPosition().x - 400, this->getPosition().y);
	}

	if (input->isPressed(sf::Keyboard::Enter) && this->getPosition() == sf::Vector2f(600, 340)) {
		//Entering the "no" button after pressing the title screen button
		audio->playSoundbyName("Cursor Back");
		this->setPosition(600, 540);
	}

}
