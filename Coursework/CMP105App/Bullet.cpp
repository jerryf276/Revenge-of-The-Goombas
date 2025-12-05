#include "Bullet.h"



Bullet::Bullet() {
	alive = false;
	speed = 400.0f;

	moving.addFrame(sf::IntRect(0, 0, 17, 17));
	//The bullet only has one frame here.
}

Bullet::~Bullet() {

}


