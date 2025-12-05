#pragma once
#include "Monster.h"
#include "Framework/Collision.h"
class Goomba : public Monster
    //Inherits from monster class, which inherits from the fighter class.
{
private:

protected:

public:
    Goomba();
    ~Goomba();
    void update(float dt) override;
    void handleInput(float);
};

