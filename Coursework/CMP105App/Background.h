#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h"
class Background : public GameObject
{
private:

public:
	Background();
	~Background();
	void update(float dt) override;
	void handleInput(float, sf::Vector2f);
	void setEdge(sf::Vector2f);
	//This is calculated by the size of the background.
	sf::Vector2f getEdge();

private:
	sf::Vector2f edge;
	
};
