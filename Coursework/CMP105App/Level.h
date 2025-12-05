#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include "Framework/BaseLevel.h"
#include "Mario.h"
#include "TreeMap.h"
#include "WaterTileset.h"
#include "GoombossOverworld.h"
#include "Background.h"

class Level : BaseLevel{
public:
	Level(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~Level();

	void handleInput(float dt) override;
	void update(float dt);
	void render();

	void setBossActivated(bool);
	bool isBossActivated();
	//To allow the battle game state to decide if the boss fight should happen or not.

private:
	// Default functions for rendering to the screen.
	

	// Default variables for level class.
	Mario mario;
	Background theme;
	Background border;

	std::array<TreeMap *, 100> tree;
	WaterTileset* water1;
	WaterTileset* water2;
	WaterTileset* water3;
	WaterTileset* water4;

	sf::Image mask;

	sf::View view;
	sf::Texture background;
	sf::Texture marioTexture;
	sf::Texture goombaTexture;
	sf::Texture goombossTexture;
	sf::Texture treeTexture;

	sf::Clock clock;
	sf::Time currentTime;
	sf::Time beforeBattleStarts;

	sf::Time cooldownLength = sf::seconds(2);
	//Time between detecting an enemy and going to the battle game state

	int encounterSteps = 0;
	//How many steps mario has been moving
	//Make this in mario class instead maybe?

	sf::RectangleShape fade;
	float alphaChannel = 255;
	//This starts in a fade in effect (black to transparent), which is used as the fourth argument for the setFillColor function in fade.

	bool enemyEncountered = false;
	bool collisionCheck = false;
	bool cooldownDone = false;
	bool bossActivated = false;

	GoombossOverworld goomboss;




};