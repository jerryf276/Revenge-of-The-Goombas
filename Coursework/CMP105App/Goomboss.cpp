#include "Goomboss.h"


Goomboss::Goomboss() {

	currentHP = 2000;
	maxHP = getCurrentHP();
	atk = 500;
	def = 500;
	name = "Goomboss";


	idle.addFrame(sf::IntRect(1, 2, 81, 93));
	idle.addFrame(sf::IntRect(89, 2, 81, 93));
	idle.addFrame(sf::IntRect(177, 2, 81, 93));
	idle.addFrame(sf::IntRect(265, 2, 81, 93));
	idle.addFrame(sf::IntRect(353, 2, 81, 93));
	idle.addFrame(sf::IntRect(441, 2, 81, 93));
	idle.addFrame(sf::IntRect(529, 2, 81, 93));
	idle.addFrame(sf::IntRect(617, 2, 81, 93));
	idle.addFrame(sf::IntRect(705, 2, 81, 93));
	idle.addFrame(sf::IntRect(793, 2, 81, 93));
	idle.addFrame(sf::IntRect(881, 2, 81, 93));

	attack1.addFrame(sf::IntRect(1, 206, 79, 96));
	attack1.addFrame(sf::IntRect(87, 206, 79, 96));
	attack1.addFrame(sf::IntRect(173, 206, 79, 96));
	attack1.addFrame(sf::IntRect(259, 206, 79, 96));
	attack1.addFrame(sf::IntRect(345, 206, 79, 96));
	attack1.addFrame(sf::IntRect(431, 206, 79, 96));
	attack1.addFrame(sf::IntRect(517, 206, 79, 96));
	attack1.addFrame(sf::IntRect(603, 206, 79, 96));
	attack1.addFrame(sf::IntRect(689, 206, 79, 96));
	attack1.addFrame(sf::IntRect(775, 206, 79, 96));


	attackAnimation.addFrame(sf::IntRect(1, 422, 79, 102));

	idle.setFrameSpeed(1.f / 12.f);
	attack1.setFrameSpeed(1.f / 12.f);
	currentAnimation = &idle;
	setTextureRect(currentAnimation->getCurrentFrame());
	setAlive(true);
	speed = 500.0f;
	target = sf::Vector2f(0, 0);

	idle.setFlipped(true);
	attack1.setFlipped(true);
	attackAnimation.setFlipped(true);

	targettedPlayer = 0;
	attackMode = false;

}


Goomboss::~Goomboss() {

}

void Goomboss::update(float dt)
{
	idle.animate(dt);
	attack1.animate(dt);
	attackAnimation.animate(dt);


	statText = getName() + ":		HP " + std::to_string(getCurrentHP()) + "/" + std::to_string(getMaxHP());
	

	if (currentTurn == true) {
		//Attacking the player
		currentAnimation = &attack1;
		speed = 500.0f;
		if (getTarget() != sf::Vector2f(0, 0)) {
			direction = getTarget() - getPosition();
			direction = VectorHelper::normalise(direction);
			//To make sure the speed of the animation is constant (Removing this will cause goomboss to decelerate when attacking.)
			velocity = direction * speed;
			//The velocity will depend on the direction and the speed that is set
			setPosition(getPosition() + (velocity * dt));
			if (VectorHelper::magnitude(getTarget() - (getPosition())) < 10.f)
			{
				//To stop goomboss from going any further when it has reached its target
				setPosition(getTarget());
			}
		}
	}

	if (getTarget() == getOriginalPos() || getTarget() == this->originalPos + sf::Vector2f(50, -20)) {
		//Movement when hit
		direction = getTarget() - getPosition();
		direction = VectorHelper::normalise(direction);
		velocity = direction * speed;
		setPosition(getPosition() + (velocity * dt));
		if (VectorHelper::magnitude(getTarget() - (getPosition())) < 10.f)
		{
			setPosition(getTarget());
		}
	}


	if (this->attacked == true) {
		//When the enemy is attacked, it will move back a little
		currentAnimation = &attackAnimation;
		this->target = this->originalPos + sf::Vector2f(50, -20);
	}

	if (this->getPosition() == this->originalPos + sf::Vector2f(50, -20)) {
		//Enemy moving to their original position after moving back a little when attacked
		currentAnimation = &attackAnimation;
		speed = 250.f;
		attacked = false;
		this->target = this->originalPos;

		if (currentHP <= 0) {
			//Killing off goomboss when its hp is at 0.
			setAlive(false);
			currentHP = 0;
		}
	}


	if (currentHP <= 0) {
		//Health cannot be lower than 0.
		currentHP = 0;
	}



	if (getPosition() == this->originalPos) {
		currentAnimation = &idle;
	}

	setTextureRect(currentAnimation->getCurrentFrame());
}

int Goomboss::getTargettedPlayer()
{
	return targettedPlayer;
}

void Goomboss::setTargettedPlayer(int target)
{
	targettedPlayer = target;
}

void Goomboss::setAttackMode(bool mode)
{
	attackMode = mode;
}

bool Goomboss::getAttackMode()
{
	return attackMode;
}
