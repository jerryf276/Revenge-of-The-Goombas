#include "Monster.h"


Monster::Monster() {
	currentHP = 0;
	atk = 0;
	def = 0;
	name = "null";
	statText = getName() + ":			HP " + std::to_string(getCurrentHP()) + "/" + std::to_string(getMaxHP());
}

Monster::~Monster() {

}

Monster::Monster(int h, int a, int d, std::string n, bool state) {
	currentHP = h;
	atk = a;
	def = d;
	name = n;
}
