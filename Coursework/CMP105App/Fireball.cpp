#include "Fireball.h"

Fireball::Fireball()
{
	moving.addFrame(sf::IntRect(5, 999, 12, 12));
	moving.addFrame(sf::IntRect(16, 999, 12, 12));
	moving.addFrame(sf::IntRect(42, 999, 12, 12));
	moving.addFrame(sf::IntRect(56, 999, 12, 12));
	moving.addFrame(sf::IntRect(68, 999, 12, 12));
	moving.setFrameSpeed(1.f / 6.f);
	currentAnimation = &moving;
	alive = false;
	speed = 400.0f;
}

Fireball::~Fireball()
{

}
