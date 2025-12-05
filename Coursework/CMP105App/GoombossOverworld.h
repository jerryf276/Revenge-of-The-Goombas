#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h"
#include "Framework/Collision.h"

class GoombossOverworld : public GameObject
{
private:
	Animation* currentAnimation;

	Animation forward;
	Animation left;
	Animation right;

	bool collided = false;


protected:

public:
	

	GoombossOverworld();
	~GoombossOverworld();
	
	void update(float dt) override;

	void setCollided(bool);
	bool getCollided();


	void collisionResponse(GameObject* collider);

};

