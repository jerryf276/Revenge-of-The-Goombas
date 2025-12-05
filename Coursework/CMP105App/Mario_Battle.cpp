#include "Mario_Battle.h"
#include <iostream>

Mario_Battle::Mario_Battle(int h, std::string n, int a, int d, int m) {
	idle.addFrame(sf::IntRect(5, 82, 25, 36));
	idle.addFrame(sf::IntRect(32, 82, 25, 36));
	idle.addFrame(sf::IntRect(59, 82, 25, 36));
	idle.addFrame(sf::IntRect(86, 82, 25, 36));

	jump[0].addFrame(sf::IntRect(35, 372, 26, 40));
	jump[1].addFrame(sf::IntRect(61, 372, 26, 40));
	jump[2].addFrame(sf::IntRect(87, 372, 26, 40));
	jump[3].addFrame(sf::IntRect(115, 372, 26, 40));

	victory.addFrame(sf::IntRect(4, 39, 26, 38));
	victory.addFrame(sf::IntRect(27, 39, 26, 38));
	victory.addFrame(sf::IntRect(51, 39, 26, 38));
	victory.addFrame(sf::IntRect(77, 39, 26, 38));
	victory.addFrame(sf::IntRect(104, 39, 26, 38));
	victory.addFrame(sf::IntRect(128, 39, 26, 38));
	victory.addFrame(sf::IntRect(151, 39, 26, 38));
	victory.addFrame(sf::IntRect(174, 39, 26, 38));
	victory.addFrame(sf::IntRect(198, 39, 26, 38));
	victory.addFrame(sf::IntRect(225, 39, 26, 38));
	victory.addFrame(sf::IntRect(251, 39, 26, 38));
	victory.addFrame(sf::IntRect(275, 39, 26, 38));

	specialAttack.addFrame(sf::IntRect(6, 899, 30, 37));
	specialAttack.addFrame(sf::IntRect(37, 899, 30, 37));
	specialAttack.addFrame(sf::IntRect(68, 899, 30, 37));
	specialAttack.addFrame(sf::IntRect(100, 899, 30, 37));
	specialAttack.setFrameSpeed(1.f / 12.f);

	dead.addFrame(sf::IntRect(165, 1285, 36, 23));

	attackAnimation.addFrame(sf::IntRect(224, 376, 25, 36));
	victory.setFrameSpeed(1.f / 12.f);

	idle.setFrameSpeed(1.f / 8.f);
	speed = 200.0f;
	currentAnimation = &idle;
	setTextureRect(currentAnimation->getCurrentFrame());
	velocity.x = 300.f;
	velocity.y = -30.0f;
	currentHP = h;
	name = n;
	atk = a;
	def = d;
	currentMP = m;
	maxHP = currentHP;
	maxMP = currentMP;
	jumpDown = false;
	chosenMove = "";
	jumpBack = false;
	statText = "HP " + std::to_string(getCurrentHP()) + " / " + std::to_string(getMaxHP()) + "	MP " + std::to_string(getCurrentMP()) + " / " + std::to_string(getMaxMP());
	originalPos = sf::Vector2f(250, 120);
}

Mario_Battle::~Mario_Battle() {

}

void Mario_Battle::update(float dt) {
	idle.animate(dt);
	attackAnimation.animate(dt);
	victory.animate(dt);
	specialAttack.animate(dt);

	for (int i = 0; i < 4; i++) {
		jump[i].animate(dt);
	}

	if (chosenMove == "Attack") {
		speed = 1000.0f;
		if (currentTurn == true) {
			velocity.y = (getPosition().x - ((getTarget().x + ((-getTarget().y) + 500)) / 2));
			//Mario's position x - (Mario's target x + ((mario's target y * - 1) + 500) / 2)
			//Y velocity starts off negative, and as mario jumps, the y velocity will get higher.
			//This would be an example of projectile motion, and this results mario jumping up in an arc
			//At halfway point, the y velocity will become positive with this equation.
			if (getPosition() == sf::Vector2f(250, 120)) {
				jumpBack = false;
				velocity.x = 350.f;
			}

			if (velocity != sf::Vector2f(0, 0)) {
				move(velocity * dt);
			}

			if (getTarget() != sf::Vector2f(0, 0)) {
				//If mario's x position is the same as the enemy's position, mario will jump straight down.
				if (getPosition().x >= getTarget().x) {
					velocity.x = 0.0f;
				}
			}
		}
	}

	

	if (getTarget() == getOriginalPos()) {
		//This is the same example as when mario jumps towards the enemy, except now he is moving back to his original position.
		velocity.y = -(getPosition().x - ((getTarget().x + ((getTarget().y) + 400)) / 2));
		
		if (jumpBack == false) {
			//Allowing mario to jump back.
			velocity.x = -500.f;
			jumpDown = false;
			jumpBack = true;
		}

		if (velocity != sf::Vector2f(0, 0)) {
			move(velocity * dt);
		}

		if ((getPosition().x <= ((originalPos.x) + (getTarget().x / 2))) && (jumpDown == false)) {
			//Mario will fall straight down when his target x is the same as his current x position
			velocity.y = (originalPos.x - getPosition().x) * - 1;
			jumpDown = true;
		}

	if (getPosition().x <= getTarget().x) {
		//Mario jumping straight down when his target x is the same as his current position.
		speed = 500.f;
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

	if (getPosition() == getTarget()) {
		//Mario will stop moving when he is back at his original position, and when he is not attacking.
		velocity = sf::Vector2f(0, 0);
	}

	if (this->getCurrentTurn() == true) {

		if (this->getPosition().x >= getTarget().x - 120) {
			this->currentAnimation = &jump[3];
		}
		else if (this->velocity.y > -150) {
			currentAnimation = &jump[2];
		}

		else {
			this->currentAnimation = &jump[1];
		}
	}
	else {
		//Mario will idle when his turn is false
		currentAnimation = &idle;
	}

	


	if (getCurrentHP() <= 0) {
		currentHP = 0;
		setAlive(false);
	}

	if (currentHP > maxHP) {
		
		currentHP = maxHP;
	}

	if (currentMP > maxMP) {
		currentMP = maxMP;
	}
	//Current HP and MP cannot be more than the max HP and MP

	if (this->attacked == true) {
		//Moving mario back a little when he is attacked by an enemy
		currentAnimation = &attackAnimation;
		speed = 300.0f;
		this->target = this->originalPos + sf::Vector2f(-50, -20);
	}

	if (this->getPosition() == this->originalPos + sf::Vector2f(-50, -20)) {
		//Once mario has moved back a little when he has been attacked, he will move back to his original position
		speed = 150.f;
		attacked = false;
		this->target = this->originalPos;
	}

	//If the two above conditions are true
	if (this->attacked == true || this->getPosition() == this->originalPos + sf::Vector2f(-50, -20)) {
		direction = getTarget() - getPosition();
		direction = VectorHelper::normalise(direction);
		velocity = direction * speed;
		setPosition(getPosition() + (velocity * dt));
		if (VectorHelper::magnitude(getTarget() - (getPosition())) < 10.f)
		{
			setPosition(getTarget());
		}
	}

	if (chosenMove != "Sp. Attack 1") {
		//Special attack animation will stop when mario isn't using his special attack. (to allow the animation to reset)
		specialAttack.stop();
	}

	if (this->getPosition() == this->originalPos) {
		if (chosenMove == "Sp. Attack 1") {
			//When mario uses his special attack
			if (currentAnimation != &specialAttack) {
				this->setSize(sf::Vector2f(85, 100));
				specialAttack.setLooping(false);
				specialAttack.play(true);
				currentAnimation = &specialAttack;
			}
		}
		else if (isAlive() == false) {
			//When mario is dead
			currentAnimation = &dead;
			this->setSize(sf::Vector2f(110, 71));
		}
		else if (winning == false) {
			//When there is at least one enemy alive
			currentAnimation = &idle;
			this->setSize(sf::Vector2f(74, 100));
		}
		else {
			//When mario wins the battle
			currentAnimation = &victory;
		}
	}

	setTextureRect(currentAnimation->getCurrentFrame());
	statText = "HP " + std::to_string(getCurrentHP()) + " / " + std::to_string(getMaxHP()) + "	MP " + std::to_string(getCurrentMP()) + " / " + std::to_string(getMaxMP());
	//Example: "Mario	HP 0/0	MP 0/0"
}



