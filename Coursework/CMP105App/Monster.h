#pragma once
#include "Fighter.h"
#include <string>
class Monster : public Fighter
//This inherits from the fighter class
{
private:
	
public:
	Monster();
	~Monster();
	Monster(int, int, int, std::string, bool);

};

