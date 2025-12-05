#include "Fighter.h"

Fighter::Fighter() 
{
	currentHP = 0;
	atk = 0;
	def = 0;
	winning = false;
}

Fighter::~Fighter() {

}
void Fighter::setCurrentHP(int health) {
	currentHP = health;
}

int Fighter::getCurrentHP() {
	return currentHP;
}

void Fighter::setMaxHP(int health) {
	maxHP = health;
}

int Fighter::getMaxHP() {
	return maxHP;
}

void Fighter::setAtk(float attack) {
	atk = attack;
}

float Fighter::getAtk() {
	return atk;
}

void Fighter::setDef(float defence) {
	def = defence;
}

float Fighter::getDef() {
	return def;
}


void Fighter::setName(std::string n) {
	name = n;
}

std::string Fighter::getName() {
	return name;
}


float Fighter::attacking(float defense) {
	//Defense parameter here represents the target's defense
	int damage = getAtk() * (100 / (100 + defense));
	return damage;
}


std::string Fighter::getStatText() {
	return statText;
}

void Fighter::setStatText(std::string stats) {
	statText = stats;
}


void Fighter::setCurrentTurn(bool cT) {
	currentTurn = cT;
}

bool Fighter::getCurrentTurn() {
	return currentTurn;
}


void Fighter::setTarget(sf::Vector2f t) {
	target = t;
}

sf::Vector2f Fighter::getTarget() {
	return target;
}

sf::Vector2f Fighter::getOriginalPos() {
	return originalPos;
}

void Fighter::setOriginalPos(sf::Vector2f oP) {
	originalPos = oP;
}

void Fighter::setAttackMode(bool atkMode)
{
	attackMode = atkMode;
}

bool Fighter::getAttackMode()
{
	return attackMode;
}

void Fighter::setAttacked(bool atkd)
{
	attacked = atkd;
}

bool Fighter::getAttacked()
{
	return attacked;
}
