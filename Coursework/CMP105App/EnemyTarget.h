#pragma once
#include "Framework/GameObject.h"
#include "Framework/Collision.h"

class EnemyTarget : public GameObject
{
	//This class is used for the goomba manager class, to allow the goomba to determine which player to attack in battle.
private:
	float defense;

protected:

public:
	EnemyTarget();
	~EnemyTarget();

	float getDefense();
	void setDefense(float);
	//Desired player's defense

};

