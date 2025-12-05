#include "Mega_Man_X.h"

Mega_Man_X::Mega_Man_X(int h, std::string n, int a, int d, int m) {
	idle.addFrame(sf::IntRect(10, 228, 39, 51));
	idle.addFrame(sf::IntRect(52, 228, 39, 51));
	idle.addFrame(sf::IntRect(94, 228, 39, 51));
	idle.setFrameSpeed(1.f / 4.f);

	attack1.addFrame(sf::IntRect(13, 679, 45, 50));
	attack1.addFrame(sf::IntRect(63, 679, 45, 50));
	attack1.setFrameSpeed(1.f / 2.f);

	victory.addFrame(sf::IntRect(17, 1461, 39, 62));
	victory.addFrame(sf::IntRect(58, 1461, 39, 62));
	victory.addFrame(sf::IntRect(99, 1461, 39, 62));
	victory.addFrame(sf::IntRect(139, 1461, 39, 62));

	specialAttack.addFrame(sf::IntRect(3, 1650, 55, 49));
	specialAttack.addFrame(sf::IntRect(57, 1650, 55, 49));
	specialAttack.addFrame(sf::IntRect(116, 1650, 55, 49));
	specialAttack.addFrame(sf::IntRect(180, 1650, 55, 49));
	specialAttack.addFrame(sf::IntRect(245, 1650, 55, 49));
	specialAttack.addFrame(sf::IntRect(313, 1650, 55, 49));
	specialAttack.setFrameSpeed(1.f / 8.f);
	specialAttack.setLooping(false);

	dead.addFrame(sf::IntRect(161, 1325, 58, 25));
	victory.setFrameSpeed(1.f / 6.f);

	attackAnimation.addFrame(sf::IntRect(55, 1211, 39, 51));
	currentAnimation = &idle;
	setTextureRect(currentAnimation->getCurrentFrame());
	attackMode = false;


	currentHP = h;
	name = n;
	atk = a;
	def = d;
	currentMP = m;
	maxHP = currentHP;
	maxMP = currentMP;
	statText = "HP " + std::to_string(getCurrentHP()) + " / " + std::to_string(getMaxHP()) + "	MP " + std::to_string(getCurrentMP()) + " / " + std::to_string(getMaxMP());
}


Mega_Man_X::~Mega_Man_X() {

}


void Mega_Man_X::update(float dt) {
	idle.animate(dt);
	attack1.animate(dt);
	attackAnimation.animate(dt);
	specialAttack.animate(dt);
	victory.animate(dt);


	setTextureRect(currentAnimation->getCurrentFrame());

	statText = "HP " + std::to_string(getCurrentHP()) + " / " + std::to_string(getMaxHP()) + "	MP " + std::to_string(getCurrentMP()) + " / " + std::to_string(getMaxMP());
	//Example: "X	HP 0/0	MP 0/0"

	if (getCurrentHP() <= 0) {
		//Killing the player when their HP reaches at 0 or below
		currentHP = 0;
		setAlive(false);
	}

	if (currentHP > maxHP) {
		currentHP = maxHP;
	}

	if (currentMP > maxMP) {
		currentMP = maxMP;
	}
	//Current HP cannot be higher than max HP

	if (chosenMove != "Sp. Attack 1") {
		specialAttack.stop();
	}

	if (chosenMove == "Sp. Attack 1") {
		//Special attack animation will play when it is time for X to use his special attack
		if (currentAnimation != &specialAttack) {
			specialAttack.reset();
			specialAttack.play(true);
			this->currentAnimation = &specialAttack;
		}
		this->setSize(sf::Vector2f(110, 98));
		this->setPosition(this->originalPos.x - 10, this->originalPos.y);
	}

	else if (attackMode == true) {
		//When X is attacking
		this->currentAnimation = &attack1;
		this->setSize(sf::Vector2f(90, 100));
	}
	else if (attacked == true) {
		//When X is attacked
		this->currentAnimation = &attackAnimation;
		this->setSize(sf::Vector2f(76, 100));
	}
	else {
		if (isAlive() == false) {
			//When X is dead
			this->currentAnimation = &dead;
			this->setSize(sf::Vector2f(114, 50));
		}
		else if (this->winning == false) {
			//When there's still at least one enemy left, and it's not X's turn
			specialAttack.reset();
			victory.stop();
			this->currentAnimation = &idle;
			this->setSize(sf::Vector2f(76, 100));
		}
		else {
			if (currentAnimation != &victory) {
				//When X has won the battle
				this->currentAnimation = &victory;
				victory.play(true);
				victory.setLooping(false);
				this->setPosition(sf::Vector2f(getPosition().x - 10, getPosition().y - 20));
			}
			this->setSize(sf::Vector2f(76, 121));
		}
		
	}

	this->setTextureRect(currentAnimation->getCurrentFrame());

	if (this->attacked == true) {
		//When X has been attacked, he will need to move back a little
		speed = 300.0f;
		this->target = this->originalPos + sf::Vector2f(-50, -20);
	}

	if ((this->getPosition() == this->originalPos + sf::Vector2f(-50, -20)) && this->attacked == true) {
		//After moving back a little, X will need to move back to his original position
		speed = 150.f;
		attacked = false;
		this->target = sf::Vector2f(250, 320);
	}

	if (this->attacked == true || this->target == sf::Vector2f(250, 320)) {
		//When X gets hit by enemy, and needs to move back or back to his original position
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
