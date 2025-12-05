#pragma once
#include <string>
class SpecialAtk
{
public:
	SpecialAtk(std::string, int, int);
	~SpecialAtk();
	std::string getAttackName();
	void setAttackName(std::string);

	void setAttackInfo(std::string);
	std::string getAttackInfo();


	void setAttackPower(int);
	int getAttackPower();

	void setMPCost(int);
	int getMPCost();

protected:

private:
	std::string attackName;
	std::string attackInfo;
	int attackPower;
	int mpCost;
};

