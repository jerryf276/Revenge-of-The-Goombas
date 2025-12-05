#include "Level.h"

Level::Level(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	// initialise game objects
	view.setSize(sf::Vector2f(1200, 675));
	//View is set to this size to allow the player to play the game correctly in ANY resolution.
	
	background.loadFromFile("gfx/grass2.png");
	theme.setSize(sf::Vector2f(7000, 1395));
	theme.setPosition(sf::Vector2f(0, 0));
	theme.setTexture(&background);

	border.setSize(sf::Vector2f(10000, 3000));
	border.setPosition(sf::Vector2f(-1000, -1000));
	border.setFillColor(sf::Color::Black);

	mask.loadFromFile("gfx/7545.png");
	mask.createMaskFromColor(sf::Color(156, 219, 255));

	goombossTexture.loadFromFile("gfx/goomboss overworld.png");

	goomboss.setSize(sf::Vector2f(250, 265));
	goomboss.setCollisionBox(sf::FloatRect(0, 0, 250, 265));
	goomboss.setTexture(&goombossTexture);
	goomboss.setPosition(6447, 50);
	
	marioTexture.loadFromImage(mask);
	mario.setSize(sf::Vector2f(100, 142));
	mario.setPosition(sf::Vector2f(100, 340));
	mario.setCollisionBox(sf::FloatRect(0, 71, 100, 71));
	mario.setTexture(&marioTexture);
	mario.setWallBoundary(theme.getSize());

	for (int i = 0; i < 4; i++) {
		tree[3 + i] = new TreeMap(sf::Vector2f(20 + (160 * i), 500));
		tree[10 + i] = new TreeMap(sf::Vector2f(1222 + (140 * i), 985));
		tree[42 + i] = new TreeMap(sf::Vector2f(2337, 0 + (100 * i)));
		tree[46 + i] = new TreeMap(sf::Vector2f(2487, 0 + (100 * i)));
	}
	for (int i = 0; i < 3; i++) {
		tree[i] = new TreeMap(sf::Vector2f(5 + (160 * i), 180));
		tree[7 + i] = new TreeMap(sf::Vector2f(1222 + (140 * i), 880));
		tree[30 + i] = new TreeMap(sf::Vector2f(660, 300 + (100 * i)));
		tree[80 + i] = new TreeMap(sf::Vector2f(2880 + (160 * i), 580));
		tree[83 + i] = new TreeMap(sf::Vector2f(2880 + (160 * i), 680));
		tree[96 + i] = new TreeMap(sf::Vector2f(3195 + (160 * i), 6));
	}

	for (int i = 0; i < 5; i++) {
		tree[33 + i] = new TreeMap(sf::Vector2f(20 + (160 * i), 600));
		tree[86 + i] = new TreeMap(sf::Vector2f(2725 + (160 * i), 1080));
		tree[91 + i] = new TreeMap(sf::Vector2f(2725 + (160 * i), 1180));
	}

	for (int i = 0; i < 8; i++) {
		tree[14 + i] = new TreeMap(sf::Vector2f(6250, 0 + (100 * i)));
		tree[22 + i] = new TreeMap(sf::Vector2f(6740, 0 + (100 * i)));
	}

	for (int i = 0; i < 2; i++) {
		tree[38 + i] = new TreeMap(sf::Vector2f(5602 + (140 * i), 910));
		tree[40 + i] = new TreeMap(sf::Vector2f(5602 + (140 * i), 1010));
	}

	for (int i = 0; i < 20; i++) {
		tree[50 + i] = new TreeMap(sf::Vector2f(3800 + (160 * i), 1200));
	}

	for (int i = 0; i < 8; i++) {
		tree[70 + i] = new TreeMap(sf::Vector2f(2000 + (160 * i), 450));
	}

	for (int i = 0; i < 2; i++) {
		tree[78 + i] = new TreeMap(sf::Vector2f(4752, 100 + (100 * i)));
	}

	tree[99] = new TreeMap(sf::Vector2f(5215, 500));
	//Overworld trees


	water1 = new WaterTileset(sf::Vector2f(3750, 50), 1);
	water2 = new WaterTileset(sf::Vector2f(5010, 20), 2);
	water3 = new WaterTileset(sf::Vector2f(1085, 70), 3);
	water4 = new WaterTileset(sf::Vector2f(2025, 980), 4);
	//Overworld water

	audio->addMusic("sfx/Into the Thick of it (Overworld Theme).flac", "Overworld Music");
	audio->addSound("sfx/Battle Encounter.flac", "Encounter");

	fade.setSize(sf::Vector2f(1200, 676));
	fade.setPosition(0, -1);
	fade.setFillColor(sf::Color(0, 0, 0, 255));
	//Used for fade in and fade out transitions
}

Level::~Level()
{

}

// handle user input
void Level::handleInput(float dt)
{
	if (input->isPressed(sf::Keyboard::Escape)) {
		gameState->setCurrentState(State::PAUSE);
	}
}

// Update game objects
void Level::update(float dt)
{
	currentTime = clock.getElapsedTime();
	//Purpose of this is for enemy encounter transitions (explained later)

	srand(time(0));

	if (enemyEncountered == false) {
		//Stop mario from moving completely (or the game in general) when an enemy is encountered
		mario.setInput(input);
		mario.handleInput(dt);
		mario.update(dt);
	}
	
	fade.setPosition(view.getCenter().x - 600, view.getCenter().y - 337.5);
	//To allow the fade effect to fill the window, and not a specific part of the overworld instead.


	goomboss.update(dt);


	view.setCenter(mario.getPosition().x + mario.getSize().x / 2, mario.getPosition().y + mario.getSize().y / 2);
	//This is to allow the camera follow mario as he moves.
	
	if (enemyEncountered == false) {
		if (alphaChannel > 0) {
			alphaChannel = alphaChannel - (dt * 200);
			fade.setFillColor(sf::Color(0, 0, 0, static_cast<int>(alphaChannel)));
		}
		//When going into the overworld, there will be a fade in effect.
	}

	if (cooldownDone == false) {
		mario.setCurrentPosition(mario.getPosition());
		encounterSteps = 40 + rand() % 21;
		//Randomly picking how many steps it will take for mario to battle another enemy (Between 40 to 60)
		cooldownDone = true;
	}

	if (mario.getStepsTaken() >= encounterSteps) {
		//Enemy has been found
		audio->playSoundbyName("Encounter");
		mario.setStepsTaken(0);
		beforeBattleStarts = clock.getElapsedTime();
		//The time frame when the enemy has been found is counted so that there will be a transition effect before going to the battle game state.
		cooldownDone = false;
		enemyEncountered = true;
		audio->stopAllMusic();
	}

	if (enemyEncountered == true) {
		//Fading out of overworld when an enemy has been found
			if (alphaChannel <= 255) {
				alphaChannel = alphaChannel + (dt * 200);
				fade.setFillColor(sf::Color(0, 0, 0, static_cast<int>(alphaChannel)));
			}
	}

	if (beforeBattleStarts != sf::seconds(0) && currentTime - beforeBattleStarts > cooldownLength) {
		gameState->setCurrentState(State::BATTLE);
		if (bossActivated == false) {
			//Boss battle with boss theme will be activated instead if the player interacted with the goal enemy.
			audio->playMusicbyName("Battle Theme");
		}
		else {
			audio->playMusicbyName("Boss Theme");
		}
		beforeBattleStarts = sf::seconds(0);
		enemyEncountered = false;
	}


	for (int y = 0; y < 100; y++) {
		//Collision for y amount of trees
		for (int i = 0; i < 9; i++) {
			//Collision for each tile of the trees
			std::vector<GameObject>* world = tree[y]->getLevel();
			if ((*world)[i].isCollider())
			{
				if (Collision::checkBoundingBox(&(mario), &(*world)[i])) {
					//Collision detection between mario and each tree tile
					mario.treeCollisionResponse(&(*world)[i], (9 * y) + i);
					collisionCheck = true;
				}
				else {
					//When mario is not colliding with a particular tree tile
					mario.outOfTreeCollision((9 * y) + i);
				}
			}
			
		}
	}

	for (int i = 0; i < 126; i++) {
		//Collision between mario and first part of water
		std::vector<GameObject>* water = water1->getLevel();
		if ((*water)[i].isCollider())
		{
			if (Collision::checkBoundingBox(&mario, &(*water)[i])) {
				mario.waterCollisionResponse(&(*water)[i], i);
				collisionCheck = true;
			}

			else {
				if (goomboss.getCollided() == true) {
					mario.outOfWaterCollision(i, true);
				}
				else if (goomboss.getCollided() == false) {
					mario.outOfWaterCollision(i, false);
				}
			}

		}
	}

	for (int i = 0; i < 104; i++) {
		//Collision between mario and second part of water
		std::vector<GameObject>* water = water4->getLevel();
		if ((*water)[i].isCollider())
		{
			if (Collision::checkBoundingBox(&mario, &(*water)[i])) {
				mario.waterCollisionResponse(&(*water)[i], i);
				collisionCheck = true;
			}

			else {
				if (goomboss.getCollided() == true) {
					mario.outOfWaterCollision(i, true);
				}
				else if (goomboss.getCollided() == false) {
					mario.outOfWaterCollision(i, false);
				}
			}

		}
	}

	for (int i = 0; i < 160; i++) {
		//Collision between mario and third part of water
		std::vector<GameObject>* water = water2->getLevel();
		if ((*water)[i].isCollider())
		{
			if (Collision::checkBoundingBox(&mario, &(*water)[i])) {
				mario.waterCollisionResponse(&(*water)[i], i);
				collisionCheck = true;
			}

			else {
				if (goomboss.getCollided() == true) {
					mario.outOfWaterCollision(i, true);
				}
				else if (goomboss.getCollided() == false) {
					mario.outOfWaterCollision(i, false);
				}
			}
		}
	}


	for (int i = 0; i < 117; i++) {
		//Collision between mario and fourth part of water
		std::vector<GameObject>* water = water3->getLevel();
		if ((*water)[i].isCollider())
		{
			if (Collision::checkBoundingBox(&mario, &(*water)[i])) {
				mario.waterCollisionResponse(&(*water)[i], i);
				collisionCheck = true;
			}

			else {
				if (goomboss.getCollided() == true) {
					mario.outOfWaterCollision(i, true);
				}
				else if (goomboss.getCollided() == false) {
					mario.outOfWaterCollision(i, false);
				}
			}
		}
	}


	if (Collision::checkBoundingBox(&mario, &goomboss)) {
		//Collision between mario and the goal enemy
		if (goomboss.getCollided() == false) {
			mario.goombossCollisionResponse(&goomboss, goomboss.getCollided());
			goomboss.setCollided(true);
		}


		if (input->isPressed(sf::Keyboard::Enter)) {
			//Activating the boss fight
			goomboss.collisionResponse(&mario);
			bossActivated = true;
			mario.setStepsTaken(2500);
		}
	}
	else {
		goomboss.setCollided(false);
		mario.goombossCollisionResponse(&goomboss, true);
	}	

}

// Render level
void Level::render()
{
	beginDraw();
	window->setView(view);
	window->draw(border);
	window->draw(theme);
	for (int i = 0; i < 100; i++) {
		tree[i]->render(window);
	}
	window->draw(goomboss);
	water1->render(window);
	water2->render(window);
	water3->render(window);
	water4->render(window);
	window->draw(mario);

	window->draw(fade);
	endDraw();
}

void Level::setBossActivated(bool activation)
{
	bossActivated = activation;
}

bool Level::isBossActivated()
{
	return bossActivated;
}

