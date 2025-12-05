#include "TreeMap.h"

TreeMap::TreeMap(sf::Vector2f treePos)
{

	this->setPosition(treePos);
	this->loadTexture("gfx/tree.png");

	this->collided = false;

	GameObject tile;

	for (int i = 0; i < 9; i++)
	{
		tile.setSize(sf::Vector2f(50, 55));
		tile.setCollisionBox(0, 0, 50, 55);
		tile.setCollider(true);
		tileSet.push_back(tile);
	}
	tileSet[0].setTextureRect(sf::IntRect(1, 1, 22, 24));
	tileSet[1].setTextureRect(sf::IntRect(24, 1, 22, 24));
	tileSet[2].setTextureRect(sf::IntRect(47, 0, 22, 24));
	tileSet[3].setTextureRect(sf::IntRect(1, 26, 22, 24));
	tileSet[4].setTextureRect(sf::IntRect(24, 26, 22, 24));
	tileSet[5].setTextureRect(sf::IntRect(47, 26, 22, 24));
	tileSet[6].setTextureRect(sf::IntRect(1, 51, 22, 24));
	tileSet[7].setTextureRect(sf::IntRect(24, 51, 22, 24));
	tileSet[8].setTextureRect(sf::IntRect(47, 51, 22, 24));

	tileSet[0].setCollisionBox(sf::FloatRect(16, 10, 34, 45));
	tileSet[1].setCollisionBox(sf::FloatRect(0, 9, 50, 46));
	tileSet[2].setCollisionBox(sf::FloatRect(0, 13, 34, 42));
	tileSet[3].setCollisionBox(sf::FloatRect(12, 0, 38, 55));
	tileSet[4].setCollisionBox(sf::FloatRect(0, 0, 50, 55));
	tileSet[5].setCollisionBox(sf::FloatRect(5, 0, 39, 55));
	tileSet[6].setCollisionBox(sf::FloatRect(27, 0, 23, 46));
	tileSet[7].setCollisionBox(sf::FloatRect(0, 0, 50, 46));
	tileSet[8].setCollisionBox(sf::FloatRect(0, 0, 24, 46));


	for (int i = 0; i < 9; i++) {
		tileSet[i].setCollider(true);
	}

	// Map dimensions
	mapDimensions = sf::Vector2u(3, 3);
	// build map
	tileMap = {
	0, 1, 2,
	3, 4, 5,
	6, 7, 8
	};
	//This tile makes up a tree
	buildLevel();
}


void TreeMap::update(float dt) {
}

void TreeMap::setCollided(bool collide)
{
	collided = collide;
}

bool TreeMap::getCollided()
{
	return collided;
}
