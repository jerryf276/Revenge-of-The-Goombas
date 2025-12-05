#include "PausePointer.h"
#include <iostream>

PausePointer::PausePointer()
{
}

PausePointer::~PausePointer()
{
}

void PausePointer::update(float dt)
{
	
}

void PausePointer::handleInput(float dt, AudioManager* audio)
{
	if (input->isPressed(sf::Keyboard::W) && this->getPosition().y > 210 && this->getPosition().x == 350) {
		//Moving up through options
		audio->playSoundbyName("Cursor Movement");
		this->setPosition(this->getPosition().x, this->getPosition().y - 130);
	}
	if (input->isPressed(sf::Keyboard::S) && this->getPosition().y < 600 && this->getPosition().x == 350) {
		//Moving down through options
		audio->playSoundbyName("Cursor Movement");
		this->setPosition(this->getPosition().x, this->getPosition().y + 130);
	}

	if (input->isPressed(sf::Keyboard::D) && this->getPosition().x == 200) {
		//Moving to "no" when asked to leave to the title screen
		audio->playSoundbyName("Cursor Movement");
		this->setPosition(this->getPosition().x + 400, this->getPosition().y);
	}
	if (input->isPressed(sf::Keyboard::A) && this->getPosition().x == 600) {
		//Moving to "yes" when asked to leave to the title screen
		audio->playSoundbyName("Cursor Movement");
		this->setPosition(this->getPosition().x - 400, this->getPosition().y);
	}

	if (input->isPressed(sf::Keyboard::Enter) && this->getPosition().x == 600) {
		//Pressing the "no" button when asked to leave the title screen
		audio->playSoundbyName("Cursor Back");
		this->setPosition(350, 600);
	}
}
