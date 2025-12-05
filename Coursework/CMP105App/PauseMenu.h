#pragma once

#include "Framework/BaseLevel.h"
#include "Framework/GameObject.h"
#include "PausePointer.h"
#include "Background.h"

class PauseMenu : BaseLevel
{
private:
	sf::Texture buttonTexture;
	sf::Texture buttonTexture2;
	sf::Texture boxTexture;
	sf::Texture pointerTexture;

	sf::Text paused;
	sf::Text buttonText[6];
	sf::Text quitText;

	sf::Font font1;

	GameObject button[6];
	GameObject box1;

	PausePointer pausePointer;

	sf::View view;

	sf::RectangleShape fade;
	float alphaChannel = 0;
	//This variable is used for the alpha colour of the fade rectangle, which represents the transparency. (0 - full transparency, 255 - no transparency)

	sf::Clock clock;
	sf::Time fadingTime;
	sf::Time currentTime;
	//This is used for the fade out effect when leaving to the title screen

	//For resetting the battle and overworld when leaving to the title screen
	bool gameOver = false;

	sf::Texture background;
	Background theme;

protected:

public:
	PauseMenu(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~PauseMenu();

	bool isGameOver();
	void setGameOver(bool);
	//If true, these will run destructors for the overworld, battle, pause screen, game over screen, and the ending screen. (To allow their values to be reset when the 
	//player chooses to return to the title screen.


	void handleInput(float dt) override;
	void update(float dt);
	void render();
};

