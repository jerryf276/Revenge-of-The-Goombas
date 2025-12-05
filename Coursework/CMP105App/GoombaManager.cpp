#include "GoombaManager.h"
#include <iostream>


GoombaManager::GoombaManager() {
	mask.loadFromFile("gfx/goomba gba.png");
	mask.createMaskFromColor(sf::Color(165, 235, 255));
	texture.loadFromImage(mask);
	target = sf::Vector2f(0, 0);
	turnManager = false;
	playerChosen = false;
	damageTaken = false;
	goombasDead = false;
	goombasSpawned = false;
	turnCount = 4;
	enemyTargetPos = sf::Vector2f(0, 0);
	//turnCount will be 4 by default so that the goombas do not attack right away, and the enemyTargetPos will be 0, 0

	for (int i = 0; i < 3; i++) {
		goombas.push_back(Goomba());
		goombas[i].setAlive(false);
		goombas[i].setTexture(&texture);
		goombas[i].setSize(sf::Vector2f(59, 70));
		goombas[i].setCollisionBox(sf::FloatRect(0, 0, 49, 70));
		goombas[i].setTarget(target);
		goombas[i].setPosition(0, 0);
		goombas[i].setCurrentTurn(false);
		goombas[i].setAttackMode(false);


		if (!font1.loadFromFile("font/arial.ttf")) {
			std::cout << "Error loading the font. " << std::endl;
		}

		if (!font2.loadFromFile("font/trebuc.ttf")) {
			std::cout << "Error loading the font. " << std::endl;
		}

		enemyStatText[i].setFont(font2);
		enemyStatText[i].setCharacterSize(24);
		enemyStatText[i].setFillColor(sf::Color::White);
		enemyStatText[i].setPosition(sf::Vector2f(850, 10 + (30 * i)));
	}
}


GoombaManager::~GoombaManager() {

}

void GoombaManager::update(float dt) {

	for (int i = 0; i < goombas.size(); i++) {
		//Updates each goomba
		if (goombas[i].isAlive()) {
			goombas[i].update(dt);
			enemyStatText[i].setString(goombas[i].getStatText());

			//Collision detection between goomba and a player
			if (Collision::checkBoundingBox(&goombas[i], &enemyTarget)) {
				if (goombas[i].getCurrentTurn() == true) {
					//Attacking a player
					damage = goombas[i].attacking(enemyTarget.getDefense());
					if (damageTaken == false) {
						attackHit = true;
					}
					if (attackHit == false) {
						//Once the player has been attacked
						goombas[i].setAttackMode(false);
						goombas[i].setTarget(goombas[i].getOriginalPos());
						playerChosen = false;
						goombas[i].setCurrentTurn(false);
						turnCount++;
						damageTaken = false;

						if (i == goombas.size() - 1) {
							//When all the goombas have attacked
							sequenceDone = true;
						}
					}
				}
				if ((playerTurn == true) && pointerPos.y == enemyStatText[i].getPosition().y + 10) {
					//Player will attack the specific goomba that they chose from the options
					damage = getTargetDmg();
					goombas[i].setCurrentHP(goombas[i].getCurrentHP() - getTargetDmg());
					playerTurn = false;
					enemyTarget.setPosition(0, 0);
					enemyTargetPos = sf::Vector2f(0, 0);
					goombas[i].setAttacked(true);
				}
			}

			



		}
		switch (turnCount) {
		//Turn for first goomba
		case 1:
			if (goombas[2].getCurrentTurn() == false) {
				goombas[0].setCurrentTurn(true);
			}
			if (!goombas[0].isAlive()) {
				goombas[0].setCurrentTurn(false);
				turnCount++;
			}
			break;
		case 2:
			//Turn for second goomba
			if (goombas[0].getCurrentTurn() == false) {
				goombas[1].setCurrentTurn(true);
			}
			if (!goombas[1].isAlive()) {
				goombas[1].setCurrentTurn(false);
				turnCount++;
			}
			break;
		case 3:
			//Turn for third goomba
			if (goombas[1].getCurrentTurn() == false) {
				goombas[2].setCurrentTurn(true);
			}
			if (!goombas[2].isAlive()) {
				goombas[2].setCurrentTurn(false);
				sequenceDone = true;
				turnManager = false;
				turnCount++;
			}
			break;
		case 4:
			//Used for ending the goombas turn in general or when it's not the goomba's turn
			if (sequenceDone == true) {
				//When the goombas have finished attacking, this will happen.
				turnManager = false;
				goombasDone = true;
			}

			else if (turnManager == true) {
				//When it is the goomba's time to attack
				goombasDone = false;
			turnCount = 1;
			}
			break;
		}


		if (goombas[i].isAlive()) {
			if (turnManager == true) {
				//Goombas choosing a random player to attack
				if ((goombas[turnCount - 1].isAlive()) && turnCount <= goombas.size()) {
					if (playerChosen == false) {
						int rng = 1 + rand() % 4;
						chosenPlayer = rng;
						playerChosen = true;
					}
				}
			}

			if (turnManager == true) {
				if (goombas[turnCount - 1].getCurrentTurn() == true) {
					if (playerChosen == true) {
						//Once the player has been chosen, the player's stats will be read from here.
						enemyTarget.setCollisionBox(getTargetBox());
						//Collision box of the chosen player
						enemyTarget.setPosition(getTargetPos());
						//Chosen player's current position
						enemyTarget.setDefense(getTargetDef());
						//Chosen player's defense
						goombas[turnCount - 1].setTarget(enemyTarget.getPosition());
						//Position where goomba will run towards when attacking
						goombas[turnCount - 1].setAttackMode(true);
						//Goomba will now run towards the player it is attacking
					}
				}
			}
		}

		for (int j = 0; j < goombas.size(); j++) {
			if (goombas[j].isAlive()) {
				if (enemyStatText[j].getPosition().y + 10 > textLimits.y) {
					//Changing the top position the pointing finger can go to when choosing which goomba to attack.
					textLimits.y = enemyStatText[j].getPosition().y + 10;
				}
				if (enemyStatText[j].getPosition().y + 10 < textLimits.x) {
					textLimits.x = enemyStatText[j].getPosition().y + 10;
					//Changing the bottom position the pointing finger can go to when choosing which goomba to attack.
				}
			}
			else if (goombas[j].isAlive() == false) {
				//When a goomba dies, this means the maximum top and bottom positions of the pointing finger will need to change.
				if (pointerChange[j] == false) {
					textLimits.y = 0;
					textLimits.x = 9999;
					pointerChange[j] = true;
					if (j == 1) {
						skipAmount = 30;
						//Pointing finger will skip 30 pixels when goomba 2 is dead. (and when goomba 1 & goomba 3 are alive)
					}
				}
			}

		}


		if (playerTurn == true && pointerPos.y == enemyStatText[i].getPosition().y + 10) {
			//Determining what goomba the player has chosen to attack
			setTargetPos(goombas[i].getPosition());
			//Current player's position
			setTargetDef(goombas[i].getDef());
			//Defense for the goomba is taken into account, used for how much damage the player will take against the goomba.
			enemyTarget.setCollisionBox(getTargetBox());
			//Current player's collision box
		}

		if ((playerTurn == false) && turnManager == false) {
			//When the player's turn is over, these values will be reset to allow for another player to attack a goomba, or to allow a goomba to attack another player.
			setTargetPos(sf::Vector2f(0, 0));
			setTargetDef(0);
			enemyTarget.setPosition(0, 0);
		}

		if (goombasSpawned == true) {
			for (int j = 0; j < 3; j++) {
				if (goombas[i].isAlive() == false) {
					//If all the goombas are dead, then this is true
					goombasDead = true;
				}
				else {
					goombasDead = false;
					j = 3;
				}
			}
		}

	}


	if (playerTurn == true) {
		enemyTarget.setPosition(enemyTargetPos);
		//The player's position will constantly update, which means this line above will need to also update when the player is attacking a goomba
	}

	

}


void GoombaManager::spawn() {
	if (goombasSpawned == false) {
		//Goombas will only spawn at the start of a battle
		for (int i = 0; i < goombas.size(); i++) {
			if (i == 0) {
				spawnPoint = sf::Vector2f(850, 180);
			}
			else if (i == 1) {
				spawnPoint = sf::Vector2f(850, 300);
			}
			else if (i == 2) {
				spawnPoint = sf::Vector2f(850, 420);
			}

			if (!goombas[i].isAlive()) {
				goombas[i].setAlive(true);
				goombas[i].setCurrentHP(300);
				goombas[i].setCurrentTurn(false);
				goombas[i].setPosition(spawnPoint);
				goombas[i].setOriginalPos(spawnPoint);
				return;
			}
			pointerChange[i] = false;
			skipAmount = 0;
		}
		//To ensure that goombas do not respawn during the battle
		goombasSpawned = true;
	}
}


void GoombaManager::deathCheck() {

}


void GoombaManager::render(sf::RenderWindow* window) {
	for (int i = 0; i < goombas.size(); i++) {
		if (goombas[i].isAlive()) {
			window->draw(goombas[i]);
			//Goomba stats will only show the goomba is alive.
			window->draw(enemyStatText[i]);
		}
	}
}


void GoombaManager::setMultipleTarget(sf::Vector2f multTar) {
	target = multTar;
}


sf::Vector2f GoombaManager::getMultipleTarget() {
	return target;
}


bool GoombaManager::getTurnManager() {
	return turnManager;
}


void GoombaManager::setTurnManager(bool trnMgr) {
	turnManager = trnMgr;
}



void GoombaManager::setChosenPlayer(int plyr) {
	chosenPlayer = plyr;
}

int GoombaManager::getChosenPlayer() {
	return chosenPlayer;
}

sf::Vector2f GoombaManager::getTargetPos() {
	return targetPos;
}

void GoombaManager::setTargetPos(sf::Vector2f pos) {
	targetPos = pos;
}


float GoombaManager::getTargetDef() {
	return targetDef;
}

void GoombaManager::setTargetDef(float tD) {
	targetDef = tD;
}

sf::FloatRect GoombaManager::getTargetBox(){
	return targetBox;
}

void GoombaManager::setTargetBox(sf::FloatRect tB)
{
	targetBox = tB;
}

float GoombaManager::getDamage()
{
	return damage;
}

void GoombaManager::setDamage(float setDmg)
{
	damage = setDmg;
}

float GoombaManager::isAttackHit()
{
	return attackHit;
}

void GoombaManager::setAttackHit(float atkHit)
{
	attackHit = atkHit;
}

bool GoombaManager::isDamageTaken()
{
	return damageTaken;
}

void GoombaManager::setDamageTaken(bool dmgTaken)
{
	damageTaken = dmgTaken;
}

bool GoombaManager::getGoombasDone()
{
	return goombasDone;
}

void GoombaManager::setGoombasDone(bool gmbasDone)
{
	goombasDone = gmbasDone;
}

void GoombaManager::setSequenceDone(bool seqDone)
{
	sequenceDone = seqDone;
}

float GoombaManager::getTargetDmg()
{
	return targetDmg;
}

void GoombaManager::setTargetDmg(float tarDmg)
{
	targetDmg = tarDmg;
}

bool GoombaManager::getPlayerTurn()
{
	return playerTurn;
}

void GoombaManager::setPlayerTurn(bool plyrTurn)
{
	playerTurn = plyrTurn;

}

void GoombaManager::setPointerPos(sf::Vector2f ptrPos)
{
	pointerPos = ptrPos;
}

sf::Vector2f GoombaManager::getPointerPos()
{
	return pointerPos;
}

void GoombaManager::setTextLimits(sf::Vector2f txtLimits)
{
	textLimits = txtLimits;
}

sf::Vector2f GoombaManager::getTextLimits()
{
	return textLimits;
}

void GoombaManager::setTurnOver(bool trnOver)
{
	turnOver = trnOver;
}

bool GoombaManager::isTurnOver()
{
	return turnOver;
}

sf::Vector2f GoombaManager::getEnemyTargetPos()
{
	return enemyTargetPos;
}

void GoombaManager::setEnemyTargetPos(sf::Vector2f targetPos)
{
	enemyTargetPos = targetPos;
}

float GoombaManager::getSkipAmount()
{
	return skipAmount;
}

void GoombaManager::setSkipAmount(float skipAmoun)
{
	skipAmount = skipAmoun;
}

void GoombaManager::setPlayerChosen(bool plyrChosen)
{
	playerChosen = plyrChosen;
}

bool GoombaManager::getPlayerChosen()
{
	return playerChosen;
}

void GoombaManager::setGoombasDead(bool dead)
{
	goombasDead = dead;
}

bool GoombaManager::getGoombasDead()
{
	return goombasDead;
}

void GoombaManager::setGoombasSpawned(bool spawn)
{
	goombasSpawned = spawn;
}

bool GoombaManager::isSequenceDone() {
	return sequenceDone;
}

