#pragma once
#include "Player.h"
class Mario_Battle : public Player
//This class inherits from the player class, which inherits from the fighter class.
{
public:
	Mario_Battle(int, std::string, int, int, int);
	~Mario_Battle();

	void update(float dt) override;


private:
	bool jumpDown;
	//When true, mario will fall straight down.
	bool jumpBack;
	//When true, mario will jump back.

	Animation jump[4];
	//4 different jumping stages.
};

