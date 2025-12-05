#include "GoombossOverworld.h"


GoombossOverworld::GoombossOverworld() {
	forward.addFrame(sf::IntRect(383, 9, 49, 52));
	left.addFrame(sf::IntRect(384, 136, 46, 53));
	right.addFrame(sf::IntRect(390, 197, 46, 53));

	currentAnimation = &forward;


}

GoombossOverworld::~GoombossOverworld() {

}

void GoombossOverworld::update(float dt)
{

	setTextureRect(currentAnimation->getCurrentFrame());
}

void GoombossOverworld::collisionResponse(GameObject* collider) {

	if ((this->getCollisionBox().top + this->getCollisionBox().height) < (collider->getCollisionBox().top + collider->getCollisionBox().height)) {
		currentAnimation = &forward;
	}
	
	else if ((this->getCollisionBox().left > collider->getCollisionBox().left)) {
		currentAnimation = &left;
	}

	else if ((this->getCollisionBox().left + this->getCollisionBox().width) < (collider->getCollisionBox().left + collider->getCollisionBox().width)) {
		currentAnimation = &right;
	}
	
}



void GoombossOverworld::setCollided(bool col) {
	collided = col;
}

bool GoombossOverworld::getCollided() {
	return collided;
}