#pragma once
#include "Framework/GameObject.h"
#include "Framework/TileMap.h"
class WaterTileset : public TileMap
{

private:
	bool collided;
	//If mario has collided with a water tile
protected:

public:
	WaterTileset(sf::Vector2f, int);

	void update(float);
	void setCollided(bool);
	bool getCollided();

};

