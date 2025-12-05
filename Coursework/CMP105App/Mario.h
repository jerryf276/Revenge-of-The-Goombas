#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h"
#include "Framework/VectorHelper.h"
class Mario : public GameObject
{
private:
	Animation walkHor;
	Animation walkUp;
	Animation walkDown;
	Animation walkDiagonalDown;
	Animation walkDiagonalUp;
	Animation* currentAnimation;

	sf::Vector2f wallBoundary;
	//Where mario should collide the wall at when he is at the very right or bottom
	sf::Vector2f currentPosition;
	bool movable[4] = { true, true, true, true };
	//0 - Up, 1 - Down, 2 - Left, 3 - Right
	//When false, the player cannot move that direction
	int stepsTaken;
	//This will be needed for random encounters, when the stepsTaken is higher than the steps before an encounter, a battle will begin
	int directionCollided[2] = {-1, -1};
	//Determines which direction the player collided with goomboss at
	//0 - Up, 1 - Down, 2 - Left, 3 - Right
	//This will be - 1 by default as mario is not colliding with anything when you begin the game
	

	int treeCollision[2][1500];
	//Collision for every tile and every tree
	//(9 x number of trees)
	//2D array, where the first index is up and down, and second is left and right
	int waterCollision[2][160];
	//Colliison for water tiles
	//2D array, where the first index is up and down, and second is left and right


public:
	Mario();
	~Mario();
	void update(float dt) override;
	void handleInput(float);
	void setWallBoundary(sf::Vector2f);
	sf::Vector2f getWallBoundary();
	void treeCollisionResponse(GameObject*, int);
	void goombossCollisionResponse(GameObject*, bool);
	void waterCollisionResponse(GameObject*, int);

	void setMovable(bool, int);

	void setCurrentPosition(sf::Vector2f);
	sf::Vector2f getCurrentPosition();

	void setStepsTaken(int);
	int getStepsTaken();

	void outOfTreeCollision(int);
	void outOfWaterCollision(int, bool);


};

