#pragma once
#include "Player.h"
class Wario : public Player
{
	//Inherits from player class, which inherits from the fighter class
private:

protected:

public:
	Wario();
	Wario(int, std::string, int, int, int);
	~Wario();

	void update(float dt) override;
};

