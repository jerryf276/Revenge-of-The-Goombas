#pragma once
#include "Fighter.h"
#include "SpecialAtk.h"
class Player : public Fighter
{
protected:
	int currentMP;
	int maxMP;
	
	std::string chosenMove;
	
	Animation victory;
	Animation specialAttack;
	Animation dead;

	SpecialAtk * spAttack;

private:

public:
	Player();
	~Player();
	Player(int, std::string, int, int, int);
	void setCurrentMP(int);
	int getCurrentMP();

	void setMaxMP(int);
	int getMaxMP();

	void setChosenMove(std::string);
	std::string getChosenMove();


	void update(float dt);
	void healing(std::string, int);

	void setWinning(bool);
	bool isWinning();

	void addSpAttack(SpecialAtk*);
	//Adding a special attack to a player

	int attacking(float, int);

};

