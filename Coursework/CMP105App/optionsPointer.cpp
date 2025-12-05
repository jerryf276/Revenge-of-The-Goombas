#include "OptionsPointer.h"

OptionsPointer::OptionsPointer()
{


}

OptionsPointer::~OptionsPointer()
{

}

void OptionsPointer::update(float dt)
{

}

void OptionsPointer::handleInput(float dt, AudioManager* audio)
{
	if (input->isPressed(sf::Keyboard::S)) {
		if (getPosition().y < 288) {
			//Moving from music volume to sfx volume
			audio->playSoundbyName("Cursor Movement");
			setPosition(getPosition().x, getPosition().y + 125);
		}
		else if (getPosition().x == 650 && getPosition().y == 288) {
			//Moving from sfx volume to full screen
			audio->playSoundbyName("Cursor Movement");
			setPosition(getPosition().x, getPosition().y + 125);
		}
		else if (getPosition().y == 413) {
		//Moving from full screen to back
			audio->playSoundbyName("Cursor Movement");
			setPosition(getPosition().x + 100, getPosition().y + 160);
		}
	}
	if (input->isPressed(sf::Keyboard::W)) {
		if (getPosition().y == 573) {
			//Moving from back to full screen
			audio->playSoundbyName("Cursor Movement");
			setPosition(650, 413);
		}
		else if (getPosition().y > 163) {
			//Moving from fullscreen to sfx volume or from sfx volume to music volume
			audio->playSoundbyName("Cursor Movement");
			setPosition(getPosition().x, getPosition().y - 125);
		}
	}
	if (input->isPressed(sf::Keyboard::A) && getPosition().x == 850) {
		//Moving from "+" to "-"
		audio->playSoundbyName("Cursor Movement");
		setPosition(getPosition().x - 200, getPosition().y);
	}

	if (input->isPressed(sf::Keyboard::D)) {
		//Moving from "-" to "+"
		if ((getPosition().x == 650) && getPosition().y != 413) {
			audio->playSoundbyName("Cursor Movement");
			setPosition(getPosition().x + 200, getPosition().y);
		}
	}

}
