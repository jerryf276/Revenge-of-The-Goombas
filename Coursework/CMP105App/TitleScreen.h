#pragma once
#include "Framework/BaseLevel.h"
#include "Framework/GameObject.h"
#include "TitleScreenPointer.h"
#include "Background.h"

class TitleScreen : BaseLevel
{
private:
	sf::Texture buttonTexture;
	sf::Texture buttonTexture2;
	sf::Texture boxTexture;
	sf::Texture pointerTexture;
	sf::Texture bannerTexture; 
	sf::Texture background;
	sf::Texture enterTexture;
	sf::Texture wasdTexture;

	Background theme;
	GameObject button[6];
	GameObject box1;
	GameObject wasdKey;
	GameObject enterKey;

	sf::Text quitText;
	sf::Text buttonText[6];


	sf::Clock clock;
	sf::Time timeBeforeGameScene;
	sf::Time currentTime;

	sf::RectangleShape fade;
	float alphaChannel = 0;
	//alphaChannel is used for how much transparency the fade rectangle will have. (0 - full transparency, 255 - no transparency)

	bool gameStarted = false;
	

	sf::Font font1;


	TitleScreenPointer titleScreenPointer;
	GameObject banner;

	sf::View view;
protected:

public:
	TitleScreen(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~TitleScreen();

	void handleInput(float dt) override;
	void update(float dt);
	void render();
};

