#include "SpecialAtk.h"

SpecialAtk::SpecialAtk(std::string atkName, int power, int cost)
{
	attackName = atkName;
	attackPower = power;
	mpCost = cost;
}

SpecialAtk::~SpecialAtk() {

}

std::string SpecialAtk::getAttackName()
{
	return attackName;
}

void SpecialAtk::setAttackName(std::string name)
{
	attackName = name;
}

void SpecialAtk::setAttackInfo(std::string info)
{
	attackInfo = info;
}

std::string SpecialAtk::getAttackInfo()
{
	return attackInfo;
}

void SpecialAtk::setAttackPower(int atkPwr)
{
	attackPower = atkPwr;
}

int SpecialAtk::getAttackPower()
{
	return attackPower;
}

void SpecialAtk::setMPCost(int cost)
{
	mpCost = cost;
}

int SpecialAtk::getMPCost()
{
	return mpCost;
}
