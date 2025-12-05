#pragma once
#include "Framework/GameObject.h"
#include "Framework/TileMap.h"
class TreeMap : public TileMap
{
private:
	bool collided;
	//If mario has collided with a tree tile
protected:

public:
	TreeMap(sf::Vector2f);
	void update(float);
	void setCollided(bool);
	bool getCollided();
};

