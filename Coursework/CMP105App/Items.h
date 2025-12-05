#pragma once
#include <string>
#include "Framework/GameObject.h"
class Items : public GameObject
{
private:
	std::string itemName;
	int hp;
	int mp;
	int itemCount;
	std::string itemString = itemName + ": x" + std::to_string(itemCount);
	//Example: "(Item name):   x0"

protected:

public:
	Items(std::string, int, int, int);
	~Items();

	void setHP(int);
	void setMP(int);
	int getHP();
	int getMP();
	void setItemName(std::string);
	std::string getItemName();
	void setItemCount(int);
	int getItemCount();
	void setItemString(std::string);
	std::string getItemString();


};

