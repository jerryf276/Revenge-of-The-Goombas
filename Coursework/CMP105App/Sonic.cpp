#include "Sonic.h"
#include <iostream>
Sonic::Sonic(int h, std::string n, int a, int d, int m) {

	idle.addFrame(sf::IntRect(10, 10, 25, 35));
	idle.addFrame(sf::IntRect(44, 10, 25, 35));
	idle.addFrame(sf::IntRect(79, 10, 25, 35));
	idle.addFrame(sf::IntRect(116, 10, 25, 35));
	idle.addFrame(sf::IntRect(154, 10, 25, 35));
	idle.addFrame(sf::IntRect(190, 10, 25, 35));
	idle.addFrame(sf::IntRect(226, 10, 25, 35));
	idle.addFrame(sf::IntRect(262, 10, 25, 35));

	attack1.addFrame(sf::IntRect(308, 287, 33, 33));
	attack1.addFrame(sf::IntRect(343, 287, 33, 33));
	attack1.addFrame(sf::IntRect(380, 287, 33, 33));
	attack1.addFrame(sf::IntRect(414, 287, 33, 33));
	attack1.addFrame(sf::IntRect(451, 288, 33, 33));
	attack1.addFrame(sf::IntRect(489, 288, 33, 33));

	victory.addFrame(sf::IntRect(291, 1571, 34, 38));
	victory.addFrame(sf::IntRect(327, 1571, 34, 38));
	victory.addFrame(sf::IntRect(362, 1571, 34, 38));
	victory.addFrame(sf::IntRect(397, 1571, 34, 38));
	victory.addFrame(sf::IntRect(433, 1571, 34, 38));
	victory.addFrame(sf::IntRect(508, 1571, 34, 38));
	victory.addFrame(sf::IntRect(544, 1571, 34, 38));
	victory.addFrame(sf::IntRect(580, 1571, 34, 38));
	victory.addFrame(sf::IntRect(624, 1571, 34, 38));
	victory.addFrame(sf::IntRect(668, 1571, 34, 38));
	victory.addFrame(sf::IntRect(712, 1571, 34, 38));

	specialAttack.addFrame(sf::IntRect(813, 431, 55, 37));
	specialAttack.addFrame(sf::IntRect(882, 431, 55, 37));
	specialAttack.addFrame(sf::IntRect(950, 431, 55, 37));
	specialAttack.addFrame(sf::IntRect(9, 491, 55, 37));
	specialAttack.addFrame(sf::IntRect(77, 491, 55, 37));
	specialAttack.addFrame(sf::IntRect(145, 491, 55, 37));
	specialAttack.setFlipped(true);

	dead.addFrame(sf::IntRect(549, 1637, 42, 25));
	
	attackAnimation.addFrame(sf::IntRect(318, 749, 33, 35));

	idle.setFrameSpeed(1.f / 8.f);
	specialAttack.setFrameSpeed(1.f / 12.f);
	victory.setFrameSpeed(1.f / 8.f);
	attack1.setFrameSpeed(1.f / 10.f);
	idle.setFlipped(true);
	attackAnimation.setFlipped(true);
	attack1.setFlipped(true);

	currentAnimation = &idle;
	setTextureRect(currentAnimation->getCurrentFrame());
	speed = 500.0f;
	originalPos = sf::Vector2f(250, 220);
	currentHP = h;
	name = n;
	atk = a;
	def = d;
	currentMP = m;
	maxHP = currentHP;
	maxMP = currentMP;
	statText = "HP " + std::to_string(getCurrentHP()) + " / " + std::to_string(getMaxHP()) + "	MP " + std::to_string(getCurrentMP()) + " / " + std::to_string(getMaxMP());
	//Example: Sonic	HP 0/0	MP 0/0
}


Sonic::~Sonic() {


}


void Sonic::update(float dt) {
	idle.animate(dt);
	attack1.animate(dt);
	victory.animate(dt);
	specialAttack.animate(dt);

	if (chosenMove == "Attack" || chosenMove == "Sp. Attack 1") {
		//Sonic attacking
		speed = 1000.f;
		if (currentTurn == true) {
			if (chosenMove == "Attack") {
				//Sonic performing a regular attack (spindash)
				currentAnimation = &attack1;
				if (getTarget() == sf::Vector2f(0, 0)) {
					attack1.setFrameSpeed(1.f / 50.f);
				}
				else {
					attack1.setFrameSpeed(1.f / 20.f);
				}
				this->setSize(sf::Vector2f(90, 90));
			}
			else if (chosenMove == "Sp. Attack 1") {
				//Sonic performing a special attack (in this case, his slide tackle)
				currentAnimation = &specialAttack;
				this->setSize(sf::Vector2f(130, 100));
			}
		}
	}

	if (getTarget() == getOriginalPos() && currentTurn == true) {
		//Sonic moving back after attacking
		currentAnimation = &attack1;
		this->setSize(sf::Vector2f(90, 90));
	}

	if (this->attacked == true && this->target == this->originalPos + sf::Vector2f(-50, -20) && this->getPosition() == this->originalPos + sf::Vector2f(-50, -20)) {
		//Sonic's target changes to original position when he is attacked and has moved back a little, or when he has attacked the enemy
		this->target = this->originalPos;
	}

	else if (this->attacked == true && this->target != this->originalPos) {
		//Sonic moving back when he is attacked
		speed = 300.0f;
		this->target = this->originalPos + sf::Vector2f(-50, -20);
	}

	else if (this->getPosition() == this->originalPos && this->attacked == true) {
		//Sonic when it is not his turn and isn't attacked
		speed = 150.f;
		attacked = false;
		this->target = sf::Vector2f(0, 0);
	}


	if (getTarget() != sf::Vector2f(0, 0)) {
		direction = getTarget() - getPosition();
		direction = VectorHelper::normalise(direction);
		//To make sure the speed of moving looks constant (Removing this will cause the sonic to look like he is decelerating constantly when moving.)
		velocity = direction * speed;
		//The velocity will depend on the direction and the speed that is set
		setPosition(getPosition() + (velocity * dt));
		if (VectorHelper::magnitude(getTarget() - (getPosition())) < 10.f)
		{
			//To stop sonic from going any further when hw has reached his target
			setPosition(getTarget());
		}
	}

	statText = "HP " + std::to_string(getCurrentHP()) + " / " + std::to_string(getMaxHP()) + "	MP " + std::to_string(getCurrentMP()) + " / " + std::to_string(getMaxMP());

	if (getCurrentHP() <= 0) {
		currentHP = 0;
		setAlive(false);
		//Sonic dying when his health reaches 0 and below.
		//His health stays at 0 as HP cannot be below 0 here.
	}

	if (currentHP > maxHP) {
		currentHP = maxHP;
	}

	if (currentMP > maxMP) {
		currentMP = maxMP;
	}
	//Max HP and MP cannot be bigger than their maximums

	if (currentTurn == true) {
		//Sonic's attack animation
		if (chosenMove == "Attack") {
			currentAnimation = &attack1;
		}

	}
	else {
		//When sonic is not attacking
		chosenMove = "";
	}
	
	if (this->getPosition() == this->originalPos && chosenMove != "Attack") {
		if (isAlive() == false) {
			//Sonic's dead animation
			currentAnimation = &dead;
			this->setSize(sf::Vector2f(110, 71));
		}
		else if (winning == false) {
			//Sonic's idle animation
				currentAnimation = &idle;
				victory.stop();
				this->setSize(sf::Vector2f(71, 100));
		}
		else {
			if (currentAnimation != &victory && winning == true) {
				//Sonic's animation when winning
				currentAnimation = &victory;
				victory.play(true);
				victory.setLooping(false);
				this->setSize(sf::Vector2f(94, 105));
				this->setPosition(getPosition().x - 10, getPosition().y);
			}
		}
	}

	if (this->attacked == true) {
		//Sonic's animation when he is attacked
		currentAnimation = &attackAnimation;
		this->setSize(sf::Vector2f(94, 100));
	}

	setTextureRect(currentAnimation->getCurrentFrame());
}
