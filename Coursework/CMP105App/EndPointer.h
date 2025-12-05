#pragma once
#include "Framework/GameObject.h"
#include "Framework/AudioManager.h"
class EndPointer : public GameObject
{
public:
	EndPointer();
	~EndPointer();


	void update(float dt) override;
	void handleInput(float, AudioManager*);
private:

protected:
	
};

