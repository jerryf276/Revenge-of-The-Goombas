#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h"
#include "Framework/Collision.h"
#include "Framework/VectorHelper.h"
class Projectile : public GameObject
{
private:

protected:
	sf::Vector2f target;
	//Where the projectile should go
	sf::Vector2f direction;
	//Direction depends on the target and current position
	//Direction = target - position
	//This vector will be normalised also so it is going at a constant speed
	float speed;
	//How fast it is going.

	Animation moving;
	Animation* currentAnimation;

public:
	Projectile();
	~Projectile();

	void update(float);

	void setTarget(sf::Vector2f);
	sf::Vector2f getTarget();
};

