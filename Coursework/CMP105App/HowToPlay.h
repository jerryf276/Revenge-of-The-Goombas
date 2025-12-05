#pragma once

#include "Framework/BaseLevel.h"
#include "Framework/GameObject.h"
#include "OptionsPointer.h"
#include "Background.h"
class HowToPlay : BaseLevel
{
private:
	sf::Text header;
	sf::Text buttonText;
	sf::Text subheaderText[2];
	sf::Text goalText[2];


	sf::Texture buttonTexture;
	sf::Texture pointerTexture;
	sf::Texture escapeTexture;
	sf::Texture enterTexture;
	sf::Texture wasdTexture;


	sf::Font font1;

	GameObject button;
	GameObject escapeKey[2];
	GameObject enterKey[2];
	GameObject wasdKey[2];
	GameObject tutorialPointer;


	sf::Text tutorialText[8];
	sf::View view;
	
	sf::Texture background;
	Background theme;

protected:

public:

	HowToPlay(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~HowToPlay();

	void handleInput(float dt) override;
	void update(float dt);
	void render();

};

