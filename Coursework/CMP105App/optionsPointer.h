#pragma once
#include "Framework/GameObject.h"
#include "Framework/AudioManager.h"

class OptionsPointer : public GameObject
{
private:

protected:

public:
	OptionsPointer();
	~OptionsPointer();


	void update(float dt) override;
	void handleInput(float, AudioManager*);
};
