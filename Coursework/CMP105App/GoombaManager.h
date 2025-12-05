#pragma once
#include "math.h"
#include "Goomba.h"
#include "Framework/Collision.h"
#include "EnemyTarget.h"
#include <vector>
class GoombaManager
{
private:
	std::vector<Goomba> goombas;
	sf::Vector2f spawnPoint;
	sf::Texture texture;
	sf::Image mask;
	sf::Vector2f target;
	sf::Text enemyStatText[3];
	sf::Vector2f textLimits;
	//Used for restrictions, such as when an enemy is dead, this will prevent the player from trying to attack a dead enemy

	sf::Font font1;
	sf::Font font2;

	bool turnManager;
	//Goombas will attack when this is true
	bool attackHit;
	//When true, this makes the goomba head back to its original position after attacking the player.
	bool playerChosen;
	//When true, this will make the goomba go towards the player they have chosen.
	bool damageTaken;
	//Once the player has dealt damage from the attack, this will be set to true.
	bool goombasDone;
	//When true, this means the goombas have officially stopped attacking for that turn.
	bool sequenceDone;
	//When true, this means the goombas have finished attacking for the turn. This bool is for interacting with goombasDone, which can only be true if this one is true.
	bool goombasDead;
	//True if all goombas are dead
	bool pointerChange[3] = {false, false, false};
	//Each index represents which enemy number. (You can have up to 3 enemies in a battle)

	
	int turnCount;
	//Turncount is what turn it's supposed to be each goomba.
	sf::FloatRect targetBox;
	//Collision box for the chosen player or player that is attacking the goomba (see battle.cpp for more)
	sf::Vector2f targetPos;
	//current position of the chosen player (see battle.cpp for more)
	sf::Vector2f enemyTargetPos;
	//Target position for where the goomba should attack
	float targetDef;
	//Defense of the chosen player
	float skipAmount = 0;
	//In the scenario where if goomba 2 was dead, which means the pointing finger can only choose from goomba 1 to goomba 3
	EnemyTarget enemyTarget;
	//Object which stores the chosen player's other attributes. (See the EnemyTarget class for what attributes it stores)
	int chosenPlayer;
	//Used to randomly decide what player the goomba will attack.
	float damage;
	//Damage the player or the goomba will deal
	float targetDmg;
	//Used for how much damage the player attacking the goomba will take  
	bool playerTurn;
	//Used to determine whether or not it is the player's turn
	sf::Vector2f pointerPos;
	//This is really used for restrictions when someone enemies are dead, or to determine which enemy gets attacked
	bool turnOver;
	//When the goombas turn is done
	bool goombasSpawned;
	//When this is true, the game will stop trying to spawn goombas.

protected:

public:
	GoombaManager();
	~GoombaManager();

	void spawn();
	void update(float dt);
	void deathCheck();
	void render(sf::RenderWindow* window);

	void setMultipleTarget(sf::Vector2f);
	sf::Vector2f getMultipleTarget();
	void setTurnManager(bool);
	bool getTurnManager();
	int getChosenPlayer();
	void setChosenPlayer(int);
	sf::Vector2f getTargetPos();
	void setTargetPos(sf::Vector2f);
	float getTargetDef();
	void setTargetDef(float);
	sf::FloatRect getTargetBox();
	void setTargetBox(sf::FloatRect);
	float getDamage();
	void setDamage(float);
	float isAttackHit();
	void setAttackHit(float);
	bool isDamageTaken();
	void setDamageTaken(bool);
	bool getGoombasDone();
	void setGoombasDone(bool);
	bool isSequenceDone();
	void setSequenceDone(bool);

	float getTargetDmg();
	void setTargetDmg(float);

	bool getPlayerTurn();
	void setPlayerTurn(bool);

	void setPointerPos(sf::Vector2f);
	sf::Vector2f getPointerPos();

	void setTextLimits(sf::Vector2f);
	sf::Vector2f getTextLimits();

	void setTurnOver(bool);
	bool isTurnOver();


	sf::Vector2f getEnemyTargetPos();
	void setEnemyTargetPos(sf::Vector2f);


	float getSkipAmount();
	void setSkipAmount(float);

	void setPlayerChosen(bool);
	bool getPlayerChosen();

	void setGoombasDead(bool);
	bool getGoombasDead();

	void setGoombasSpawned(bool);





};

