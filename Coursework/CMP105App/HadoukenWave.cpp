#include "HadoukenWave.h"

HadoukenWave::HadoukenWave()
{
	moving.addFrame(sf::IntRect(421, 1083, 65, 43));
	moving.addFrame(sf::IntRect(536, 1083, 65, 43));
	moving.addFrame(sf::IntRect(421, 1125, 65, 43));
	moving.addFrame(sf::IntRect(536, 1126, 65, 43));

	moving.setFrameSpeed(1.f / 15.f);
	alive = false;
	speed = 400.0f;
}

HadoukenWave::~HadoukenWave()
{
}
