#pragma once
//#include "Goomba.h"
#include "Monster.h"
class Goomboss : public Monster
	//This inherits from the monster class, which inherits from the fighter class.
{
public:
	Goomboss();
	~Goomboss();

	void update(float dt) override;

	int getTargettedPlayer();
	void setTargettedPlayer(int);


	void setAttackMode(bool);
	bool getAttackMode();


private:
	int targettedPlayer;
	//Picked at random, this determines what player Goomboss will attack.
	bool attackMode;
	//If true, the goomboss will run towards the player and attack

protected:

};

