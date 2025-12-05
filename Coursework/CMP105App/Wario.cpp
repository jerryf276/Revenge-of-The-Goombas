#include "Wario.h"
Wario::Wario() {

}

Wario::~Wario() {

}


Wario::Wario(int h, std::string n, int a, int d, int m) {

	idle.addFrame(sf::IntRect(6, 43, 36, 38));
	idle.addFrame(sf::IntRect(43, 43, 36, 38));
	idle.addFrame(sf::IntRect(81, 43, 36, 38));
	idle.addFrame(sf::IntRect(118, 43, 36, 38));
	idle.addFrame(sf::IntRect(155, 43, 36, 38));
	idle.addFrame(sf::IntRect(190, 43, 36, 38));
	idle.addFrame(sf::IntRect(224, 43, 36, 38));
	idle.addFrame(sf::IntRect(259, 43, 36, 38));
	idle.setFrameSpeed(1.f / 8.f);


	attack1.addFrame(sf::IntRect(5, 678, 36, 33));
	attack1.addFrame(sf::IntRect(42, 678, 36, 33));
	attack1.addFrame(sf::IntRect(78, 678, 36, 33));
	attack1.addFrame(sf::IntRect(115, 678, 36, 33));
	attack1.addFrame(sf::IntRect(150, 678, 36, 33));

	victory.addFrame(sf::IntRect(99, 1294, 42, 38));
	victory.addFrame(sf::IntRect(144, 1294, 42, 38));
	victory.addFrame(sf::IntRect(189, 1294, 42, 38));
	victory.addFrame(sf::IntRect(233, 1294, 42, 38));
	victory.addFrame(sf::IntRect(278, 1294, 42, 38));
	victory.addFrame(sf::IntRect(322, 1294, 42, 38));
	victory.setFrameSpeed(1.f / 8.f);

	specialAttack.addFrame(sf::IntRect(242, 1346, 30, 30));
	specialAttack.addFrame(sf::IntRect(272, 1346, 30, 30));
	specialAttack.addFrame(sf::IntRect(302, 1346, 30, 30));
	specialAttack.addFrame(sf::IntRect(332, 1346, 30, 30));
	specialAttack.addFrame(sf::IntRect(362, 1346, 30, 30));
	specialAttack.addFrame(sf::IntRect(392, 1346, 30, 30));
	specialAttack.addFrame(sf::IntRect(422, 1346, 30, 30));

	specialAttack.setFrameSpeed(1.f / 20.f);

	dead.addFrame(sf::IntRect(144, 2214, 33, 35));
	attackAnimation.addFrame(sf::IntRect(6, 451, 33, 34));
	idle.setFrameSpeed(1.f / 8.f);

	currentAnimation = &idle;
	setTextureRect(currentAnimation->getCurrentFrame());

	currentTurn = false;
	speed = 500.0f;

	currentHP = h;
	name = n;
	atk = a;
	def = d;
	currentMP = m;
	maxHP = currentHP;
	maxMP = currentMP;
	statText = "HP " + std::to_string(getCurrentHP()) + " / " + std::to_string(getMaxHP()) + "	MP " + std::to_string(getCurrentMP()) + " / " + std::to_string(getMaxMP());
	//Example: Wario	HP 0/0	MP 0/0
}



void Wario::update(float dt) {
	idle.animate(dt);
	attack1.animate(dt);
	attackAnimation.animate(dt);
	victory.animate(dt);
	specialAttack.animate(dt);

	
	if (chosenMove == "Attack" || chosenMove == "Sp. Attack 1") {
		//Wario attacking
		if (chosenMove == "Attack") {
			//Wario performing a regular attack (charging)
			speed = 700.f;
		}
		else if (chosenMove == "Sp. Attack 1") {
			//Wario performing a special attack (in this case, his roll attack)
			speed = 700.f;
			if (getTarget() == sf::Vector2f(0, 0)) {
				//Wario charging up his special attack
				specialAttack.setFrameSpeed(1.f / 50.f);
			}
		}
		if (currentTurn == true) {
			if (getTarget() != sf::Vector2f(0, 0)) {
				//Wario moving with his special attack
				specialAttack.setFrameSpeed(1.f / 20.f);
			}
		}
	}

	if (getTarget() == getOriginalPos() || (currentTurn == true && getTarget() != sf::Vector2f(0, 0))) {
		//Wario moving towards the enemy or moving back to his original position after attacking
		direction = getTarget() - getPosition();
		direction = VectorHelper::normalise(direction);
		velocity = direction * speed;
		//The velocity will depend on the direction and the speed that is set
		setPosition(getPosition() + (velocity * dt));
		if (VectorHelper::magnitude(getTarget() - (getPosition())) < 10.f)
		{
			//To stop Wario from going any further when hw has reached his target
			setPosition(getTarget());
		}
	}
	statText = "HP " + std::to_string(getCurrentHP()) + " / " + std::to_string(getMaxHP()) + "	MP " + std::to_string(getCurrentMP()) + " / " + std::to_string(getMaxMP());

	if (getCurrentHP() <= 0) {
		//Wario dying, also his current HP cannot go below 0
		currentHP = 0;
		setAlive(false);
	}

	if (currentHP > maxHP) {
		currentHP = maxHP;
	}

	if (currentMP > maxMP) {
		currentMP = maxMP;
	}
	//Current HP and MP can never be higher than their maximums

	if (chosenMove == "Attack") {
		//Wario's attacking animation
			this->currentAnimation = &attack1;
			this->setSize(sf::Vector2f(109, 100));
	}
	else if (chosenMove == "Sp. Attack 1") {
		//Wario's special attack animation
			this->currentAnimation = &specialAttack;
			this->setSize(sf::Vector2f(95, 95));
	}

	else if (attacked == true) {
		//Wario's animation of him getting hit
		this->currentAnimation = &attackAnimation;
		this->setSize(sf::Vector2f(97, 100));
	}
	else {
		if (isAlive() == false) {
			//Wario's dead animation
			if (currentAnimation != &dead) {
				this->currentAnimation = &dead;
				dead.setFlipped(true);
				//this->setPosition(getPosition().x + 30, getPosition().y);
				this->setSize(sf::Vector2f(100, 107));
			}
		}
		else if (winning == false) {
			//When it isn't wario's turn and he isn't attacked
			this->currentAnimation = &idle;
			this->setSize(sf::Vector2f(95, 100));
		}
		else {
			//When wario has won the battle
			if (this->currentAnimation != &victory) {
				currentAnimation = &victory;
				this->setSize(sf::Vector2f(113, 100));
				this->setPosition(getPosition().x - 20, getPosition().y);
			}
		}
	}
	setTextureRect(currentAnimation->getCurrentFrame());

	if (this->attacked == true && this->target == this->originalPos + sf::Vector2f(-50, -20) && this->getPosition() == this->originalPos + sf::Vector2f(-50, -20)) {
		//When wario has moved back when being attacked, therefore he has to move back to his original position
		this->target = this->originalPos;
	}

	else if (this->attacked == true && this->target != this->originalPos) {
		//When wario has been attacked, he will need to move back a little to show that he has been attacked
		speed = 300.0f;
		this->target = this->originalPos + sf::Vector2f(-50, -20);
	}

	else if (this->getPosition() == this->originalPos && this->attacked == true) {
		//When wario has moved back to his original position, he will stay still until he needs to attack or when he gets attacked again
		speed = 150.f;
		attacked = false;
		this->target = sf::Vector2f(0, 0);
	}

	if (this->attacked == true && (this->target == this->originalPos + sf::Vector2f(-50, -20) || this->target != this->originalPos)) {
		//For wario moving forward or back after being attacked
		direction = getTarget() - getPosition();
		direction = VectorHelper::normalise(direction);
		velocity = direction * speed;
		setPosition(getPosition() + (velocity * dt));
		if (VectorHelper::magnitude(getTarget() - (getPosition())) < 10.f)
		{
			setPosition(getTarget());
		}
	}
}