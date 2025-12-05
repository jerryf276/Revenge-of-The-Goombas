#include "Player.h"
void Player::setCurrentMP(int m) {
	currentMP = m;
}

int Player::getCurrentMP() {
	return currentMP;
}

void Player::setMaxMP(int m) {
	maxMP = m;
}

int Player::getMaxMP() {
	return maxMP;
}


Player::Player() {
	setAlive(true);
}

Player::Player(int h, std::string n, int a, int d, int m) {
	currentHP = h;
	name = n;
	atk = a;
	def = d;
	target = sf::Vector2f(0, 0);
	speed = 500.0f;
	currentMP = m;
	maxHP = currentHP;
	maxMP = currentMP;
	currentTurn = false;
	statText = getName() + ":			HP " + std::to_string(getCurrentHP()) + "/" + std::to_string(getMaxHP()) + "	MP " + std::to_string(getCurrentMP()) + "/" + std::to_string(getMaxMP());
}


Player::~Player() {

}


void::Player::setChosenMove(std::string cM) {
	chosenMove = cM;
}

std::string Player::getChosenMove() {
	return chosenMove;
}

void Player::update(float dt) {
	
}

void Player::healing(std::string name, int points) {
	//Points represents the amount of hp/mp points an item has. (Only has one parameter for points as no multi HP/MP items exist.
	if (name == "Potion") {
		currentHP = currentHP + points;
	}
	else if (name == "Ether") {
		currentMP = currentMP + points;
	}
	else if (name == "Revive") {
		currentHP = currentHP + points;
		setAlive(true);
	}
}

void Player::setWinning(bool win)
{
	winning = win;
}

bool Player::isWinning()
{
	return winning;
}

void Player::addSpAttack(SpecialAtk* attackToAdd)
{
	spAttack = attackToAdd;
}


int Player::attacking(float defense, int spAttackPwr) {
	//Difference with this one is that this takes in special attack power. (As players have special attacks, unlike enemies)
	int damage = (getAtk() + spAttackPwr) * (100 / (100 + defense));
	return damage;
}