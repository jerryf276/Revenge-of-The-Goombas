#pragma once
#include "Player.h"
class Sonic : public Player
{
	//Inherits from player class, which inherits from the fighter class
private:

protected:

public:
	Sonic(int, std::string, int, int, int);
	~Sonic();

	void update(float dt) override;


};

