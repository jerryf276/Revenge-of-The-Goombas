#pragma once
#include "Framework/GameObject.h"
#include "Framework/AudioManager.h"
class TitleScreenPointer : public GameObject
{
private:

protected:

public:
	TitleScreenPointer();
	~TitleScreenPointer();


	void update(float dt) override;
	void handleInput(float, AudioManager*);
};

