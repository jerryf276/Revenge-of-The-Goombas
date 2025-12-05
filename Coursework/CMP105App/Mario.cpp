#include "Mario.h"
#include <iostream>

Mario::Mario() {
	//Setting up walk animation
	walkDown.addFrame(sf::IntRect(6, 11, 24, 34));
	walkDown.addFrame(sf::IntRect(27, 11, 24, 34));
	walkDown.addFrame(sf::IntRect(48, 11, 24, 34));
	walkDown.addFrame(sf::IntRect(69, 11, 24, 34));
	walkDown.addFrame(sf::IntRect(90, 11, 24, 34));
	walkDown.addFrame(sf::IntRect(111, 11, 24, 34));
	walkDown.addFrame(sf::IntRect(132, 11, 24, 34));
	walkDown.addFrame(sf::IntRect(153, 11, 24, 34));
	walkDown.setFrameSpeed(1.f / 10.f);

	walkHor.addFrame(sf::IntRect(6, 89, 24, 34));
	walkHor.addFrame(sf::IntRect(27, 89, 24, 34));
	walkHor.addFrame(sf::IntRect(48, 89, 24, 34));
	walkHor.addFrame(sf::IntRect(69, 89, 24, 34));
	walkHor.addFrame(sf::IntRect(90, 89, 24, 34));
	walkHor.addFrame(sf::IntRect(111, 89, 24, 34));
	walkHor.addFrame(sf::IntRect(132, 89, 24, 34));
	walkHor.addFrame(sf::IntRect(153, 89, 24, 34));
	walkHor.setFrameSpeed(1.f / 10.f);

	currentAnimation = &walkDown;

	walkUp.addFrame(sf::IntRect(6, 172, 24, 34));
	walkUp.addFrame(sf::IntRect(27, 172, 24, 34));
	walkUp.addFrame(sf::IntRect(48, 172, 24, 34));
	walkUp.addFrame(sf::IntRect(69, 172, 24, 34));
	walkUp.addFrame(sf::IntRect(90, 172, 24, 34));
	walkUp.addFrame(sf::IntRect(111, 172, 24, 34));
	walkUp.addFrame(sf::IntRect(132, 172, 24, 34));
	walkUp.addFrame(sf::IntRect(153, 172, 24, 34));
	walkUp.setFrameSpeed(1.f / 10.f);

	walkDiagonalDown.addFrame(sf::IntRect(6, 50, 24, 34));
	walkDiagonalDown.addFrame(sf::IntRect(26, 50, 24, 34));
	walkDiagonalDown.addFrame(sf::IntRect(46, 50, 24, 34));
	walkDiagonalDown.addFrame(sf::IntRect(67, 50, 24, 34));
	walkDiagonalDown.addFrame(sf::IntRect(87, 50, 24, 34));
	walkDiagonalDown.addFrame(sf::IntRect(107, 50, 24, 34));
	walkDiagonalDown.addFrame(sf::IntRect(128, 50, 24, 34));
	walkDiagonalDown.addFrame(sf::IntRect(148, 50, 24, 34));
	walkDiagonalDown.setFrameSpeed(1.f / 10.f);

	walkDiagonalUp.addFrame(sf::IntRect(6, 131, 24, 34));
	walkDiagonalUp.addFrame(sf::IntRect(26, 131, 24, 34));
	walkDiagonalUp.addFrame(sf::IntRect(46, 131, 24, 34));
	walkDiagonalUp.addFrame(sf::IntRect(67, 131, 24, 34));
	walkDiagonalUp.addFrame(sf::IntRect(87, 131, 24, 34));
	walkDiagonalUp.addFrame(sf::IntRect(107, 131, 24, 34));
	walkDiagonalUp.addFrame(sf::IntRect(128, 131, 24, 34));
	walkDiagonalUp.addFrame(sf::IntRect(148, 131, 24, 34));
	walkDiagonalUp.setFrameSpeed(1.f / 10.f);

	stepsTaken = 0;
}


Mario::~Mario() {

}

void Mario::update(float dt) {

	walkHor.animate(dt);
	walkDown.animate(dt);
	walkUp.animate(dt);
	walkDiagonalDown.animate(dt);
	walkDiagonalUp.animate(dt);

	if (this->velocity.x != 0 && this->velocity.y != 0) {
		//Step counting for diagonal movement
		if (abs(this->currentPosition.x - this->getPosition().x) > 50 * cos(3.1415926 / 4) && abs(this->currentPosition.y - this->getPosition().y) > 50 * cos(3.1415926 / 4)) {
			stepsTaken++;
			this->currentPosition = this->getPosition();
		}
	}
	else if (this->velocity.x != 0) {
		//Step counting for moving left or right
		if (abs(this->currentPosition.x - this->getPosition().x) > 50) {
			stepsTaken++;
			this->currentPosition = this->getPosition();
		}			
	}
	else if (this->velocity.y != 0) {
		//Step counting for moving up or down
		if (abs(this->currentPosition.y - this->getPosition().y) > 50) {
			stepsTaken++;
			this->currentPosition = this->getPosition();
		}
	}
}

void Mario::handleInput(float dt) {
	velocity.x = 0;
	velocity.y = 0;

	if (input->isKeyDown(sf::Keyboard::D) && input->isKeyDown(sf::Keyboard::W)) {
		//If mario is moving north east
		currentAnimation = &walkDiagonalUp;
		walkDiagonalUp.setFlipped(false);
		setTextureRect(currentAnimation->getCurrentFrame());
		if (((getPosition().x + getSize().x) > getWallBoundary().x) || (getPosition().y < 0) || (movable[3] == false || movable[0] == false)) {
			//If mario has collided with a game object or the wall at this direction
			velocity.x = 0.f;
			velocity.y = 0.0f;
		}
		else {
			//If mario is colliding with nothing at this direction
			velocity.x = 300 * cos(3.1415926 / 4);
			velocity.y = -300 * cos(3.1415926 / 4);
		}

	}

	else if (input->isKeyDown(sf::Keyboard::W) && input->isKeyDown(sf::Keyboard::A)) {
		//If mario is moving north west
		currentAnimation = &walkDiagonalUp;
		walkDiagonalUp.setFlipped(true);
		setTextureRect(currentAnimation->getCurrentFrame());
		if ((getPosition().x < 0) || (getPosition().y < 0) || (movable[0] == false || movable[2] == false)) {
			//If mario has collided with a game object or the wall at this direction
			velocity.x = 0.0f;
			velocity.y = 0.0f;
		}

		else {
			//If mario is colliding with nothing at this direction
			velocity.x = -300 * cos(3.1415926 / 4);
			velocity.y = -300 * cos(3.1415926 / 4);
		}
	}

	else if (input->isKeyDown(sf::Keyboard::S) && input->isKeyDown(sf::Keyboard::D)) {
		//If mario is moving south east
		currentAnimation = &walkDiagonalDown;
		walkDiagonalDown.setFlipped(false);
		setTextureRect(currentAnimation->getCurrentFrame());
		if (((getPosition().x + getSize().x) > getWallBoundary().x) || ((getPosition().y + getSize().y) > getWallBoundary().y) || (movable[1] == false || movable[3] == false)) {
			//If mario has collided with a game object or the wall at this direction
			velocity.x = 0.f;
			velocity.y = 0.f;
		}
		else {
			//If mario is colliding with nothing at this direction
			velocity.x = 300 * cos(3.1415926 / 4);
			velocity.y = 300 * cos(3.1415926 / 4);
		}
	}

	else if (input->isKeyDown(sf::Keyboard::A) && input->isKeyDown(sf::Keyboard::S)) {
		//If mario is moving south west
		currentAnimation = &walkDiagonalDown;
		walkDiagonalDown.setFlipped(true);
		setTextureRect(currentAnimation->getCurrentFrame());
		if (getPosition().x < 0 || ((getPosition().y + getSize().y) > getWallBoundary().y) || (movable[1] == false || movable[2] == false)) {
			//If mario has collided with a game object or the wall at this direction
			velocity.x = 0.0f;
			velocity.y = 0.0f;
		}
		
		else {
			//If mario is colliding with nothing at this direction
			velocity.x = -300 * cos(3.1415926 / 4);
			velocity.y = 300 * cos(3.1415926 / 4);
		}
	}

	else if (input->isKeyDown(sf::Keyboard::D) && !input->isKeyDown(sf::Keyboard::A)) {
		//If mario is moving right
		currentAnimation = &walkHor;
		setTextureRect(currentAnimation->getCurrentFrame());
		if (((getPosition().x + getSize().x) > getWallBoundary().x) || (movable[3] == false)) {
			//If mario has collided with a game object or the wall at this direction
			velocity.x = 0.f;
		}
		else {
			//If mario is colliding with nothing at this direction
			velocity.x = 300.0f;
		}
		velocity.y = 0.f;
		walkHor.setFlipped(false);
	}
	else if (input->isKeyDown(sf::Keyboard::A) && !input->isKeyDown(sf::Keyboard::D)) {
		//If mario is moving left
		currentAnimation = &walkHor;
		setTextureRect(currentAnimation->getCurrentFrame());
		if (getPosition().x < 0 || movable[2] == false) {
			//If mario has collided with a game object or the wall at this direction
			velocity.x = 0.0f;
		}
		else {
			//If mario is colliding with nothing at this direction
			velocity.x = -300.0f;
		}
		walkHor.setFlipped(true);
	}
	else if (input->isKeyDown(sf::Keyboard::S) && !input->isKeyDown(sf::Keyboard::W)) {
		//If mario is moving down
		currentAnimation = &walkDown;
		setTextureRect(currentAnimation->getCurrentFrame());
		if (((getPosition().y + getSize().y) > getWallBoundary().y) || (movable[1] == false)) {
			//If mario has collided with a game object or the wall at this direction
			velocity.y = 0.f;
		}
		else {
			//If mario is colliding with nothing at this direction
			velocity.y = 300.0f;
		}
	
	}
	else if (input->isKeyDown(sf::Keyboard::W) && !input->isKeyDown(sf::Keyboard::S)) {
	//If mario is moving up
		currentAnimation = &walkUp;
		setTextureRect(currentAnimation->getCurrentFrame());
		if ((getPosition().y < 0) || movable[0] == false) {
			//If mario has collided with a game object or the wall at this direction
			velocity.y = 0.0f;
		}
		else {
			//If mario is colliding with nothing at this direction
			velocity.y = -300.0f;
		}
	}

	else {
	//If mario is staying still
		setTextureRect(currentAnimation->getCurrentFrame());
		velocity.x = 0;
		velocity.y = 0;
		walkHor.reset();
		walkDown.reset();
		walkUp.reset();
		walkDiagonalDown.reset();
		walkDiagonalUp.reset();
	}

	move(velocity * dt);
}



void Mario::setWallBoundary(sf::Vector2f wall) {
	wallBoundary = wall;
}

sf::Vector2f Mario::getWallBoundary() {
	return wallBoundary;
}

void Mario::treeCollisionResponse(GameObject* collider, int currentTile)
{

	if (treeCollision[0][currentTile] == 0) {
		if (input->isPressed(sf::Keyboard::W)) {
			treeCollision[0][currentTile] = 1;
			this->setPosition(this->getPosition().x, this->getPosition().y + 2);
			//Moving mario back a little to allow him to still move in other directions
			movable[treeCollision[0][currentTile] - 1] = false;
		}
		else if (input->isPressed(sf::Keyboard::S)) {
			//If the three colliding with mario is south
			treeCollision[0][currentTile] = 2;
			this->setPosition(this->getPosition().x, this->getPosition().y - 2);
			//Moving mario back a little to allow him to still move in other directions
			movable[treeCollision[0][currentTile] - 1] = false;
		}
	}
	if (treeCollision[1][currentTile] == 0) {
		if (input->isPressed(sf::Keyboard::A)) {
		//If the tree colliding with mario is west
		treeCollision[1][currentTile] = 3;
		this->setPosition(this->getPosition().x + 2, this->getPosition().y);
		//Moving mario back a little to allow him to still move in other directions
		movable[treeCollision[1][currentTile] - 1] = false;
		}
		else if (input->isPressed(sf::Keyboard::D)) {
		//If the tree colliding with mario is east
		treeCollision[1][currentTile] = 4;
		this->setPosition(this->getPosition().x - 2, this->getPosition().y);
		//Moving mario back a little to allow him to still move in other directions
		movable[treeCollision[1][currentTile] - 1] = false;
		}
	}


}

void Mario::outOfTreeCollision(int currentTile) {

	if (treeCollision[0][currentTile] != 0 || treeCollision[1][currentTile] != 0) {
		if (treeCollision[0][currentTile] == 1) {
			//If the tree that mario previously collided with was north 
			movable[0] = true;
			treeCollision[0][currentTile] = 0;
		}
		else if (treeCollision[0][currentTile] == 2) {
			//If the tree that mario previously collided with was south
			movable[1] = true;
			treeCollision[0][currentTile] = 0;
		}
		if (treeCollision[1][currentTile] == 3) {
			//If the tree that mario previously collided with was east
			movable[2] = true;
			treeCollision[1][currentTile] = 0;
		}
		else if (treeCollision[1][currentTile] == 4) {
			//If the tree that mario previously collided with was west
			movable[3] = true;
			treeCollision[1][currentTile] = 0;
		}
	}
}

void Mario::goombossCollisionResponse(GameObject* collider, bool collided)
{
	if (collided == false) {
		if (input->isPressed(sf::Keyboard::W)) {
			//If mario collides with goomboss when moving upwards
			movable[0] = false;
			directionCollided[0] = 0;
		}
		else if (input->isPressed(sf::Keyboard::S)) {
			//If mario collides with goomboss when moving downwards
			movable[1] = false;
			directionCollided[0] = 1;
		}
		if (input->isPressed(sf::Keyboard::A)) {
			//If mario collides with goomboss when moving left
			movable[2] = false;
			directionCollided[1] = 2;
		}
		else if (input->isPressed(sf::Keyboard::D)) {
			//If mario collides with goomboss when moving right
			movable[3] = false;
			directionCollided[1] = 3;
		}
	}

	if (collided == true) {
		//When there is no more collision with mario and goomboss
		if (directionCollided[0] == 0 || directionCollided[0] == 1) {
			//If mario previously collided with goomboss when moving up/down
			movable[directionCollided[0]] = true;
		}
		if (directionCollided[1] == 2 || directionCollided[1] == 3) {
			//If mario previously collided with goomboss when moving left/right
			movable[directionCollided[1]] = true;
		}

		directionCollided[0] = -1;
		directionCollided[1] = -1;
		//Resetting the values as mario is no longer colliding with anything
	}
}

void Mario::waterCollisionResponse(GameObject* collider, int currentTile) {
		if (waterCollision[0][currentTile] == 0) {
			//Mario colliding with the water when moving up/down
			if (input->isPressed(sf::Keyboard::W)) {
				//When moving up
				waterCollision[0][currentTile] = 1;
				this->setPosition(this->getPosition().x, this->getPosition().y + 2);
				//Moving mario back a little to allow him to still move in other directions
				movable[waterCollision[0][currentTile] - 1] = false;
			}
			else if (input->isPressed(sf::Keyboard::S)) {
				//When moving down
				waterCollision[0][currentTile] = 2;
				this->setPosition(this->getPosition().x, this->getPosition().y - 2);
				//Moving mario back a little to allow him to still move in other directions
				movable[waterCollision[0][currentTile] - 1] = false;
			}
		}
		if (waterCollision[1][currentTile] == 0) {
			//Mario colliding with the water when moving left/right
			if (input->isPressed(sf::Keyboard::A)) {
				//When moving left
				waterCollision[1][currentTile] = 3;
				this->setPosition(this->getPosition().x + 2, this->getPosition().y);
				//Moving mario back a little to allow him to still move in other directions
				movable[waterCollision[1][currentTile] - 1] = false;
			}
			else if (input->isPressed(sf::Keyboard::D)) {
				//When moving right
				waterCollision[1][currentTile] = 4;
				this->setPosition(this->getPosition().x - 2, this->getPosition().y);
				//Moving mario back a little to allow him to still move in other directions
				movable[waterCollision[1][currentTile] - 1] = false;
			}
		}
}


void Mario::outOfWaterCollision(int currentTile, bool otherCollision) {
	if (waterCollision[0][currentTile] != 0 || waterCollision[1][currentTile] !=0) {
		if (waterCollision[0][currentTile] == 1) {
			//If the water that mario previously collided with was north 
			movable[0] = true;
			waterCollision[0][currentTile] = 0;
		}
		else if (waterCollision[0][currentTile] == 2) {
			//If the water that mario previously collided with was south
			movable[1] = true;
			waterCollision[0][currentTile] = 0;
		}
		if (waterCollision[1][currentTile] == 3) {
			//If the water that mario previously collided with was east
			movable[2] = true;
			waterCollision[1][currentTile] = 0;
		}
		else if (waterCollision[1][currentTile] == 4) {
			//If the water that mario previously collided with was west
			movable[3] = true;
			waterCollision[1][currentTile] = 0;
		}
	}
}

void Mario::setMovable(bool condition, int index)
{
	movable[index] = condition;
}

void Mario::setCurrentPosition(sf::Vector2f currentPos)
{
	currentPosition = currentPos;

}

void Mario::setStepsTaken(int steps)
{
	stepsTaken = steps;
}

int Mario::getStepsTaken()
{
	return stepsTaken;
}




