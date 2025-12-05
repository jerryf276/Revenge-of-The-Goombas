#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h"
#include "Framework/Collision.h"
#include "Framework/VectorHelper.h"
#include <string>

class Fighter : public GameObject
{
//Players and enemies both use this class.
protected:
	int maxHP;
	int currentHP;
	std::string name;
	std::string statText;
	float atk;
	float def;

	Animation idle;
	Animation attackAnimation;
	//Enemy/Player being attacked
	Animation attack1;
	//Attack animation for player/enemy
	Animation* currentAnimation;

	bool currentTurn;
	//This represents the player/enemy's turn
	bool attackMode;
	//When enabled, this will let the player/enemy attack
	bool attacked;
	//If true, enemy/player will show themselves being attacked.
	bool winning;
	sf::Vector2f target;
	//Where the player/enemy will move to, whether that's their original position or their opposing role.
	sf::Vector2f direction;
	//The direction the enemy/player goes is determined by the target minus the current position.
	float speed;
	//How quick the player/enemy goes when attacking


	sf::Vector2f originalPos;
	//This needs to be calculated so that the enemy/player can go back to their original position when going over to attack their target.
private:
	
public:
	Fighter();
	~Fighter();
	void setCurrentHP(int);
	int getCurrentHP();
	void setMaxHP(int);
	int getMaxHP();
	void setAtk(float);
	float getAtk();
	void setDef(float);
	float getDef();
	void setName(std::string);
	std::string getName();

	void setStatText(std::string);
	std::string getStatText();

	float attacking(float);
	//This function will return how much damage the player/enemy's attack has on their target

	void setTarget(sf::Vector2f);
	sf::Vector2f getTarget();


	void setCurrentTurn(bool);
	bool getCurrentTurn();

	sf::Vector2f getOriginalPos();
	void setOriginalPos(sf::Vector2f);

	void setAttackMode(bool);
	bool getAttackMode();

	void setAttacked(bool);
	bool getAttacked();

};

