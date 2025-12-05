#include "Projectile.h"

Projectile::Projectile() {

}

Projectile::~Projectile() {

}

void Projectile::update(float dt) {
	if (alive == true) {
		currentAnimation = &moving;
		moving.animate(dt);
		if (getTarget() != sf::Vector2f(0, 0)) {
			
			direction = getTarget() - getPosition();
			direction = VectorHelper::normalise(direction);
			//To make sure the speed of moving looks constant (Removing this will cause the projectile to look like it is decelerating constantly when moving.)
			velocity = direction * speed;
			//The velocity will depend on the direction and the speed that is set
			setPosition(getPosition() + (velocity * dt));
			if (VectorHelper::magnitude(getTarget() - (getPosition())) < 10.f)
			{
				//To stop the projectile from going any further when it has reached its target
				setPosition(getTarget());
			}
		}
		setTextureRect(currentAnimation->getCurrentFrame());
	}
}

void Projectile::setTarget(sf::Vector2f t) {
	target = t;
}

sf::Vector2f Projectile::getTarget() {
	return target;
}