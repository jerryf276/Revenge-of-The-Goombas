#include "Items.h"

Items::Items(std::string name, int health, int magic, int count) {
	itemName = name;
	hp = health;
	mp = magic;
	itemCount = count;
}

Items::~Items() {

}

void Items::setHP(int health)
{
	hp = health;
}

void Items::setMP(int magic)
{
	mp = magic;
}

int Items::getHP()
{
	return hp;
}

int Items::getMP()
{
	return mp;
}

void Items::setItemName(std::string name)
{
	itemName = name;
}

std::string Items::getItemName()
{
	return itemName;
}

void Items::setItemCount(int count)
{
	itemCount = count;
}

int Items::getItemCount()
{
	return itemCount;
}

void Items::setItemString(std::string itemStr)
{
	itemString = itemStr;
}

std::string Items::getItemString()
{
	return itemString;
}
