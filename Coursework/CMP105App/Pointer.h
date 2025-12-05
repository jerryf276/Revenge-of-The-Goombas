#pragma once
#include "Framework/GameObject.h"
#include "Framework/AudioManager.h"

class Pointer : public GameObject {
private:
	sf::Vector2f currentPosition;
	sf::Vector2f currentPosition2;

	sf::Vector2f enemyOptionLimits;
	bool allowed;
	//This will be false when the user tries to use an item they don't have or use a special attack when they don't have enough MP
	float skippingEnemy2 = 0;
	//When enemy 2 dies, this will stop the pointer from hovering over the missing name from the dead enemy when the user selects attack or has chosen their special attack.
	std::string mode = "";
	//Used for showing special attacks or items, depending on the mode
protected:

public:
	Pointer();
	~Pointer();

	void update(float dt) override;
	void handleInput(float, AudioManager*);

	void setEnemyOptionLimits(sf::Vector2f);
	//To stop the pointing finger from hovering over a dead enemy, or go beyond the list of the three enemies
	sf::Vector2f getEnemyOptionLimits();

	float getSkippingEnemy2();
	void setSkippingEnemy2(float);


	bool isAllowed();
	void setAllowed(bool);

	std::string getMode();
	void setMode(std::string);

};