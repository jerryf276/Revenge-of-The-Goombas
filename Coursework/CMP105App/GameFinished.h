#pragma once

#include "Framework/BaseLevel.h"
#include "Framework/GameObject.h"
#include "EndPointer.h"
#include "Background.h"
class GameFinished : BaseLevel
{
public:
	GameFinished(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~GameFinished();

	void handleInput(float);
	void update(float);
	void render();

	bool isGameOver();
	void setGameOver(bool);
	//If true, these will run destructors for the overworld, battle, pause screen, game over screen, and the ending screen. (To allow their values to be reset when the 
	//player chooses to retry or return to the title screen.
protected:

private:
	bool gamesOver = false;
	//When the player hits Title screen or Restart, this will be true so that the game can be reset.

	sf::Texture buttonTexture;
	sf::Texture buttonTexture2;
	sf::Texture pointerTexture;
	sf::Texture boxTexture;
	sf::View view;
	GameObject box1;
	//Box that pops up when the player is asked if they are sure they want to leave to the title screen

	GameObject button[4];
	sf::Font font1;
	sf::Text buttonText[4];
	sf::Text gameOver;
	sf::Text credits;
	sf::Text quitText;
	

	sf::Clock clock;
	sf::Time timeBeforeGameScene;
	sf::Time currentTime;

	sf::RectangleShape fade;
	float alphaChannel = 255;
	//This starts in a fade in effect (black to transparent), which is used as the fourth argument for the setFillColor function in fade.

	EndPointer endPointer;


	sf::Texture background;
	Background theme;


};

