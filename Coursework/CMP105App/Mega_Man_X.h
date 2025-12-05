#pragma once
#include "Player.h"
class Mega_Man_X : public Player
//This class inherits from the player class, which inherits from the fighter class.
{
private:

protected:

public:
	Mega_Man_X(int, std::string, int, int, int);
	~Mega_Man_X();

	void update(float dt) override;
};

