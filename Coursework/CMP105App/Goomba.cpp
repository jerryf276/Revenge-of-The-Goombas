#include "Goomba.h"

Goomba::Goomba() {
	currentHP = 300;
	maxHP = getCurrentHP();
	atk = 200;
	def = 200;
	name = "Goomba";

	idle.addFrame(sf::IntRect(4, 28, 22, 26));
	idle.addFrame(sf::IntRect(27, 28, 22, 26));
	idle.addFrame(sf::IntRect(50, 28, 22, 26));
	idle.addFrame(sf::IntRect(73, 28, 22, 26));
	idle.addFrame(sf::IntRect(96, 28, 22, 26));
	idle.addFrame(sf::IntRect(119, 28, 22, 26));
	idle.addFrame(sf::IntRect(142, 28, 22, 26));
	idle.addFrame(sf::IntRect(165, 28, 22, 26));

	attack1.addFrame(sf::IntRect(4, 61, 22, 26));
	attack1.addFrame(sf::IntRect(27, 61, 22, 26));
	attack1.addFrame(sf::IntRect(50, 61, 22, 26));
	attack1.addFrame(sf::IntRect(73, 61, 22, 26));
	attack1.addFrame(sf::IntRect(96, 61, 22, 26));
	attack1.addFrame(sf::IntRect(119, 61, 22, 26));
	attack1.addFrame(sf::IntRect(144, 61, 22, 26));
	attack1.addFrame(sf::IntRect(167, 61, 22, 26));

	attackAnimation.addFrame(sf::IntRect(240, 161, 22, 26));
	

	idle.setFrameSpeed(1.f / 8.f);
	attack1.setFrameSpeed(1.f / 12.f);
	currentAnimation = &idle;
	setTextureRect(currentAnimation->getCurrentFrame());
	setAlive(true);
	speed = 500.0f;
	target = sf::Vector2f(0, 0);
	//When target is 0, the goomba will not move, therefore this is the default value.
}

Goomba::~Goomba() {

}

void Goomba::update(float dt) {
	idle.animate(dt);
	attack1.animate(dt);
	attackAnimation.animate(dt);


	statText = getName() + ":			HP " + std::to_string(getCurrentHP()) + "/" + std::to_string(getMaxHP());
	//"Goomba:     HP XX/XX"
	

	if (currentTurn == true) {
		speed = 500.0f;
		//When the goomba is attacking
		if (getTarget() != sf::Vector2f(0, 0)) {
			currentAnimation = &attack1;
			direction = getTarget() - getPosition();
			direction = VectorHelper::normalise(direction);
			//To make sure the speed of moving looks constant (Removing this will cause the goomba to look like it is decelerating constantly when attacking.)
			velocity = direction * speed;
			//The velocity will depend on the direction and the speed that is set
			setPosition(getPosition() + (velocity * dt));
			if (VectorHelper::magnitude(getTarget() - (getPosition())) < 10.f)
			{
				//To stop the goomba from going any further when it has reached its target
				setPosition(getTarget());
			}
		}
	}

	if (getTarget() == getOriginalPos() || this->target == this->originalPos + sf::Vector2f(50, -20)) {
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
		//When attacked and moved over a little, which means the enemy will need to move back to its original position
		currentAnimation = &attackAnimation;
		speed = 250.f;
		attacked = false;
		this->target = this->originalPos;

		if (currentHP <= 0) {
			//Like any RPG, characters will die when its HP is at 0.
			setAlive(false);
		}
	}

	if (currentHP <= 0) {
		//HP cannot be lower than 0, when it's 0, that means the enemy is dead.
		currentHP = 0;
	}

	if (getPosition() == this->originalPos || this->getTarget() == sf::Vector2f(0, 0)){
		//When the enemy is not attacked and doesn't need to attack any players at the moment, it will do its normal animation
		currentAnimation = &idle;
	}

	setTextureRect(currentAnimation->getCurrentFrame());

}

void Goomba::handleInput(float dt) {
	
}