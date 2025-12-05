#pragma once

#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Framework/GameObject.h"
#include "Background.h"
#include "Goomboss.h"
#include "GoombaManager.h"
#include "Mario_Battle.h"
#include "Sonic.h"
#include "Mega_Man_X.h"
#include "Wario.h"
#include "Pointer.h"
#include "Bullet.h"
#include "Fireball.h"
#include "HadoukenWave.h"
#include "Items.h"
#include "SpecialAtk.h"

class Battle : BaseLevel
{
public:
	Battle(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~Battle();

	void handleInput(float dt) override;
	void update(float dt);
	void render();

	void setBossMode(bool);
	bool getBossMode();
	//If true, the battle will be goomboss, if false the battle will be regular goombas.

private:
	sf::View view;

	sf::Texture background;
	sf::Texture marioTexture;
	sf::Texture sonicTexture;
	sf::Texture xTexture;
	sf::Texture warioTexture;
	sf::Texture pointerTexture;
	sf::Texture bulletTexture;
	sf::Texture arrowTexture;
	sf::Texture textBox;
	sf::Texture goombossTexture;

	sf::Image maskMario;
	sf::Image maskX;
	sf::Image maskWario;
	
	sf::Font font1;
	sf::Font font2;

	sf::Text playerStatText[4];
	sf::Text nameText[4];
	sf::Text BattleOptions[3];
	sf::Text spAttackOptions[3];
	//There is only one special attack here at the moment due to time constraints of the assignment, in the future (such as the summer) I intend to add more special attacks to characters.
	sf::Text attackString;
	sf::Text itemString[3];
	sf::Text eventString;
	sf::Text info;
	//Info regarding special attacks/items
	sf::Text goombossStats;

	Background theme;

	Pointer battlePointer;

	std::string chosenItem;
	int itemPoints;
	//How much HP/MP should be healed to a player when an item is chosen
	int turn = 1;
	//1 - Mario's turn, 2 - Sonic's turn, 3 - Mega Man X's turn, 4 - Sonic's turn, 5 - Goombas/Goomboss's turn
	bool battleStarted = false;
	//Becomes true when the battle has faded in.
	bool turnOver = false;
	//True as soon as a player has attacked an enemy
	bool bossMode = false;
	//Goomboss will be the enemy if true, if false the enemies will be goombas
	bool playersDead = false;
	//Game over screen will run if this is true
	bool attackExecuted = false;
	//When this becomes true, the player will go up and attack the enemy or the enemy will go up and attack the player.
	float damage;
	//How much damage is taken from the player or goomboss enemy. (Regular goombas get their damage taken in the goombaManager class
	float alphaChannel = 255;

	Bullet bullet;
	Fireball fireball;
	HadoukenWave hadouken;

	Mario_Battle mario{ 500, "Mario", 200, 200, 100};
	Sonic sonic{ 450, "Sonic", 220, 180, 125 };
	Mega_Man_X megaMan{ 400, "X", 180, 220, 150 };
	Wario wario{ 600, "Wario", 200, 240, 80 };
	//1 - HP, 2 - Name, 3 - Atk, 4 - Def, 5 - MP
	GameObject arrow;

	GameObject textBox1;
	GameObject textBox2;
	GameObject textBox3;
	GameObject textBox4;
	GameObject textBox5;
	GameObject textBox6;


	Items potion{"Potion", 300, 0, 5};
	//1 - Name, 2 - HP, 3 - MP, 4 - Number of potions
	Items ether{"Ether", 0, 50, 5};
	//1 - Name, 2 - HP, 3 - MP, 4 - Number of ethers
	Items revive{"Revive", 200, 0, 3};
	//1 - Name, 2 - HP, 3 - MP, 4 - Number of revives

	GoombaManager goombas;
	Goomboss goomboss;

	SpecialAtk * specialAttack[4];
	//1 - Mario's special attack, 2 - Sonic's special attack, 3 - Mega Man X's special attack, 4 - Wario's special attack

	sf::Clock clock;
	//This will be used for waiting between some attacks, and for the fade out transition when ending the battle

	sf::Time transitionTime;
	sf::Time timeBeforeAttack;
	sf::Time cooldownTime;
	sf::Time currentTime;

	sf::RectangleShape fade;
	

};

