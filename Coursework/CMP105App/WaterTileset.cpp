#include "WaterTileset.h"

WaterTileset::WaterTileset(sf::Vector2f pos, int type)
{
	this->setPosition(pos);
	this->loadTexture("gfx/Game Boy Advance - Pokemon FireRed LeafGreen - Tileset 2.png");

	GameObject tile;

	for (int i = 0; i < 9; i++)
	{
		tile.setSize(sf::Vector2f(50, 50));
		tile.setCollisionBox(0, 0, 50, 50);
		//Collision box of each tile
		tile.setCollider(true);
		tileSet.push_back(tile);
	}

	tileSet[0].setTextureRect(sf::IntRect(171, 1, 16, 16));
	tileSet[1].setTextureRect(sf::IntRect(188, 1, 16, 16));
	tileSet[2].setTextureRect(sf::IntRect(205, 1, 16, 16));
	tileSet[3].setTextureRect(sf::IntRect(171, 18, 16, 16));
	tileSet[4].setTextureRect(sf::IntRect(188, 18, 16, 16));
	tileSet[5].setTextureRect(sf::IntRect(205, 18, 16, 16));
	tileSet[6].setTextureRect(sf::IntRect(171, 35, 16, 16));
	tileSet[7].setTextureRect(sf::IntRect(188, 35, 16, 16));
	tileSet[8].setTextureRect(sf::IntRect(205, 35, 16, 16));


	tileSet[0].setCollisionBox(sf::FloatRect(0, 0, 50, 50));
	tileSet[1].setCollisionBox(sf::FloatRect(0, 0, 50, 50));
	tileSet[2].setCollisionBox(sf::FloatRect(0, 0, 50, 50));
	tileSet[3].setCollisionBox(sf::FloatRect(0, 0, 50, 50));
	tileSet[4].setCollisionBox(sf::FloatRect(0, 0, 50, 50));
	tileSet[5].setCollisionBox(sf::FloatRect(0, 0, 50, 50));
	tileSet[6].setCollisionBox(sf::FloatRect(0, 0, 50, 50));
	tileSet[7].setCollisionBox(sf::FloatRect(0, 0, 50, 50));
	tileSet[8].setCollisionBox(sf::FloatRect(0, 0, 50, 50));

	for (int i = 0; i < 9; i++) {
		tileSet[i].setCollider(true);
	}

	if (type == 1) {
		mapDimensions = sf::Vector2u(14, 9);

		tileMap = {
			0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 8 };
		//1st water tile
	}

	else if (type == 2) {
		mapDimensions = sf::Vector2u(20, 8);

		tileMap = {
			0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 8
			//2nd water tile
		};

	}

	else if (type == 3) {
		mapDimensions = sf::Vector2u(13, 9);

		tileMap = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2,
					3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
					3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
					3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
					3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
					3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
					3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
					3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
					6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 8 };
//3rd water file
	}

	else if (type == 4) {
		mapDimensions = sf::Vector2u(13, 8);

		tileMap = {
			0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5,
			6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 8 };
	}
	//4th water tile
	buildLevel();
}

void WaterTileset::update(float dt)
{

}

void WaterTileset::setCollided(bool collide)
{
	collided = collide;
}

bool WaterTileset::getCollided()
{
	return collided;
}
