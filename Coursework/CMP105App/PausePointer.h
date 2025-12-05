#pragma once
#include "Framework/GameObject.h"
#include "Framework/AudioManager.h"
class PausePointer : public GameObject
{
private:

protected:

public:
	PausePointer();
	~PausePointer();


	void update(float dt) override;
	void handleInput(float, AudioManager*);
};

