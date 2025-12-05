#pragma once

#include "Framework/BaseLevel.h"
#include "Framework/GameObject.h"
#include "OptionsPointer.h"
#include "Background.h"
class OptionsMenu : BaseLevel
{
private:
	sf::Texture buttonTexture1;
	sf::Texture buttonTexture2;
	sf::Texture buttonTexture3;
	sf::Texture buttonTexture4;
	sf::Texture buttonTexture5;
	sf::Texture pointerTexture;
	sf::Texture cross;
	sf::Texture tick;


	sf::Text optionsText[6];
	sf::Text header;
	sf::Text plus[2];
	sf::Text minus[2];
	sf::Text options[3];
	sf::Text buttonText;
	sf::Text currentNumberText[2];

	int currentNumber[2];
	std::string currentNumberString[2];
	//This is for the current number set for the music and sfx volume.

	GameObject button[6];
	GameObject fullScreenIndicator;
	//Cross - if disabled, tick - if enabled
	OptionsPointer optionsPointer;

	sf::Font font1;

	sf::View view;

	sf::Texture background;
	Background theme;
protected:

public:
	OptionsMenu(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~OptionsMenu();

	void handleInput(float dt) override;
	void update(float dt);
	void render();
};

