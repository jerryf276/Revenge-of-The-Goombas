#include "Pointer.h"
#include <iostream>

Pointer::Pointer() {
	currentPosition = sf::Vector2f(0, 0);
	allowed = true;
}

Pointer::~Pointer() {

}

void Pointer::update(float dt) {

}

void Pointer::handleInput(float dt, AudioManager* audio) {
	//sf::Vector2f currentPosition;
	if (isAlive() && allowed == true) {
		if (getPosition().x == 660 && input->isPressed(sf::Keyboard::S) && getPosition().y < 630) {
			//When the pointing finger is pointing towards character names and going down from that list
			audio->playSoundbyName("Cursor Movement");
			setPosition(getPosition().x, getPosition().y + 30);
		}
		if (getPosition().x == 660 && input->isPressed(sf::Keyboard::W) && getPosition().y > 540) {
			//When the pointing finger is pointing towards character names and going up from that list
			audio->playSoundbyName("Cursor Movement");
			setPosition(getPosition().x, getPosition().y - 30);
		}

		if ((input->isPressed(sf::Keyboard::S) && getPosition().y < 600 && getPosition().x <= 400)) {
			//When at the first two boxes on the bottom left and going down from the lists of those boxes.
			//In other words, going down from battle options or item options
			if (mode != "Sp. Attack") {
				audio->playSoundbyName("Cursor Movement");
				setPosition(getPosition().x, getPosition().y + 25);
			}
		}
		if ((input->isPressed(sf::Keyboard::W) && getPosition().y > 550 && getPosition().x <= 400)) {
			//When at the first two boxes on the bottom left and going down from the lists of those boxes.
			//In other words, going down from battle options or item options
			audio->playSoundbyName("Cursor Movement");
			setPosition(getPosition().x, getPosition().y - 25);
		}

		if (getPosition().x == 400 && input->isPressed(sf::Keyboard::Enter)) {
			//When selecting an item
			if (mode == "Item") {
				audio->playSoundbyName("Cursor Movement");
				currentPosition = getPosition();
				setPosition(660, 540);
			}
		}

		if (input->isPressed(sf::Keyboard::Escape)) {
			if (getPosition().x == 660) {
				//When at the point when choosing who to heal and going back to the item list
				audio->playSoundbyName("Cursor Back");
				setPosition(currentPosition);
			}
			else if (getPosition().x == 400) {
				//When at the point of choosing a special attack or item and going back to the command list
				audio->playSoundbyName("Cursor Back");
				setPosition(currentPosition2);
				mode = "";
			}
			else if (getPosition().x == 810) {
				//When about to choose an enemy and going back to the previous option
				audio->playSoundbyName("Cursor Back");
				setPosition(currentPosition);
			}
		}


		if ((input->isPressed(sf::Keyboard::S) && getPosition().x == 810) && (getPosition().y < enemyOptionLimits.y)) {
			//Moving down through all possible enemy options
			audio->playSoundbyName("Cursor Movement");
			setPosition(getPosition().x, getPosition().y + (30 + skippingEnemy2));
		}
		if ((input->isPressed(sf::Keyboard::W) && getPosition().x == 810) && (getPosition().y > enemyOptionLimits.x)) {
			//Moving up through all possible enemy options
			audio->playSoundbyName("Cursor Movement");
			setPosition(getPosition().x, getPosition().y - (30 + skippingEnemy2));
		}

		if (getPosition().x == 400 && mode == "Sp. Attack" && input->isPressed(sf::Keyboard::Enter)) {
			//Choosing a special attack
			audio->playSoundbyName("Cursor Movement");
			currentPosition = getPosition();
			setPosition(810, enemyOptionLimits.x);
		}

		if (((getPosition().y == 575 && getPosition().x == 100) || (getPosition().y == 600 && getPosition().x == 100)) && input->isPressed(sf::Keyboard::Enter)) {
			audio->playSoundbyName("Cursor Movement");
			if (this->getPosition().y == 600) {
				//Selecting the "Item" option
				mode = "Item";
			}
			else {
				//Selecting the "Sp. Attack" option
				mode = "Sp. Attack";
			}
			currentPosition2 = getPosition();
			setPosition(getPosition().x + 300, 550);
		}
		if (((getPosition().x == 100) && getPosition().y == 550) && input->isPressed(sf::Keyboard::Enter)) {
			//Selecting a regular attack
			audio->playSoundbyName("Cursor Movement");
			mode = "Attack";
			currentPosition = getPosition();
			setPosition(810, enemyOptionLimits.x);
		}
		
	
		
	}
}

void Pointer::setEnemyOptionLimits(sf::Vector2f enemyLimits)
{
	enemyOptionLimits = enemyLimits;
}

sf::Vector2f Pointer::getEnemyOptionLimits()
{
	return enemyOptionLimits;
}

float Pointer::getSkippingEnemy2()
{
	return skippingEnemy2;
}

void Pointer::setSkippingEnemy2(float skipEnemy2)
{
	skippingEnemy2 = skipEnemy2;
}

bool Pointer::isAllowed()
{
	return allowed;
}

void Pointer::setAllowed(bool allow)
{
	allowed = allow;
}

std::string Pointer::getMode()
{
	return mode;
}

void Pointer::setMode(std::string type)
{
	mode = type;
}


