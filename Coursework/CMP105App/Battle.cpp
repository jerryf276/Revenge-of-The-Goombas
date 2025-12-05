#include "Battle.h"
#include <iostream>

Battle::Battle(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud) {
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	//Initalise game objects

	maskMario.loadFromFile("gfx/Mario GBA (Battle).png");
	maskMario.createMaskFromColor(sf::Color(140, 198, 255));

	maskWario.loadFromFile("gfx/Wario.png");
	maskWario.createMaskFromColor(sf::Color(165, 235, 255));

	maskX.loadFromFile("gfx/Mega Man X.png");
	maskX.createMaskFromColor(sf::Color(0, 64, 128));
	
	arrowTexture.loadFromFile("gfx/triangle_right.png");
	goombossTexture.loadFromFile("gfx/goomboss.png");

	arrow.setSize(sf::Vector2f(35, 35));
	arrow.setPosition(sf::Vector2f(0, 0));
	arrow.setTexture(&arrowTexture);
	arrow.setAlive(true);

	specialAttack[0] = new SpecialAtk("Fireball", 100, 10);
	specialAttack[1] = new SpecialAtk("Sonic Tackle", 90, 12);
	specialAttack[2] = new SpecialAtk("Hadouken", 130, 15);
	specialAttack[3] = new SpecialAtk("Roll", 80, 8);
	//1 - Name, 2 - Power, 3 - MP cost

	marioTexture.loadFromImage(maskMario);
	mario.setSize(sf::Vector2f(74, 100));
	mario.setPosition(sf::Vector2f(250, 120));
	mario.setOriginalPos(sf::Vector2f(250, 120));
	mario.setTexture(&marioTexture);
	mario.setCollisionBox(sf::FloatRect(0, 0, 74, 100));
	mario.addSpAttack(specialAttack[0]);

	sonicTexture.loadFromFile("gfx/sonic_gba.png");

	xTexture.loadFromImage(maskX);
	warioTexture.loadFromImage(maskWario);
	bulletTexture.loadFromFile("gfx/X_ammo.png");

	textBox.loadFromFile("gfx/textBox.png");

	textBox1.setSize(sf::Vector2f(210,85));
	textBox1.setPosition(sf::Vector2f(90, 540));
	textBox1.setTexture(&textBox);

	textBox2.setSize(sf::Vector2f(230, 85));
	textBox2.setPosition(sf::Vector2f(390, 540));
	textBox2.setTexture(&textBox);

	textBox3.setSize(sf::Vector2f(520, 140));
	textBox3.setPosition(sf::Vector2f(640, 520));
	textBox3.setTexture(&textBox);

	textBox4.setSize(sf::Vector2f(405, 100));
	textBox4.setPosition(sf::Vector2f(795, 5));
	textBox4.setTexture(&textBox);

	textBox5.setSize(sf::Vector2f(300, 80));
	textBox5.setAlive(false);
	textBox5.setPosition(sf::Vector2f(10, 10));
	textBox5.setTexture(&textBox);

	textBox6.setSize(sf::Vector2f(300, 60));
	textBox6.setPosition(600 - (textBox6.getSize().x / 2), 5);
	textBox6.setAlive(false);
	textBox6.setTexture(&textBox);

	sonic.setSize(sf::Vector2f(71, 100));
	sonic.setPosition(sf::Vector2f(250, 220));
	sonic.setTexture(&sonicTexture);
	sonic.setCollisionBox(sf::FloatRect(0, 0, 71, 100));
	sonic.addSpAttack(specialAttack[1]);

	megaMan.setSize(sf::Vector2f(76, 100));
	megaMan.setPosition(sf::Vector2f(250, 320));
	megaMan.setOriginalPos(megaMan.getPosition());
	megaMan.setTexture(&xTexture);
	megaMan.setCollisionBox(sf::FloatRect(0, 0, 76, 100));
	megaMan.addSpAttack(specialAttack[2]);

	bullet.setSize(sf::Vector2f(20, 20));
	bullet.setPosition(sf::Vector2f(332, 344));
	bullet.setTexture(&bulletTexture);
	bullet.setCollisionBox(sf::FloatRect(0, 0, 20, 20));

	fireball.setSize(sf::Vector2f(30, 30));
	fireball.setPosition(sf::Vector2f(310, 180));
	fireball.setTexture(&marioTexture);
	fireball.setCollisionBox(sf::FloatRect(0, 0, 30, 30));

	hadouken.setSize(sf::Vector2f(100, 70));
	hadouken.setPosition(sf::Vector2f(315, 337));
	hadouken.setTexture(&xTexture);
	hadouken.setCollisionBox(sf::FloatRect(0, 0, 100, 70));

	wario.setSize(sf::Vector2f(95, 100));
	wario.setPosition(sf::Vector2f(250, 420));
	wario.setOriginalPos(wario.getPosition());
	wario.setTexture(&warioTexture);
	wario.setCollisionBox(sf::FloatRect(0, 0, 71, 100));
	wario.addSpAttack(specialAttack[3]);

	pointerTexture.loadFromFile("gfx/final fantasy pointer.png");
	battlePointer.setSize(sf::Vector2f(40, 20));
	battlePointer.setPosition(sf::Vector2f(100, 550));
	battlePointer.setTexture(&pointerTexture);
	battlePointer.setAlive(true);
	
	view.setCenter(sf::Vector2f(1200 / 2, 675 / 2));
	view.setSize(sf::Vector2f(1200, 675));
	//To allow the battle to work correctly in any resolution

	for (int i = 0; i < 4; i++) {
		playerStatText[i].setFont(font2);
		playerStatText[i].setCharacterSize(24);
		playerStatText[i].setFillColor(sf::Color::White);
		playerStatText[i].setPosition(sf::Vector2f(800, 530 + (i * 30)));
	}

	for (int i = 0; i < 3; i++) {
		itemString[i].setFont(font2);
		itemString[i].setCharacterSize(24);
		itemString[i].setFillColor(sf::Color::White);
		itemString[i].setPosition(440, 540 + (25 * i));

		spAttackOptions[i].setFont(font2);
		spAttackOptions[i].setCharacterSize(24);
		spAttackOptions[i].setFillColor(sf::Color::White);
		spAttackOptions[i].setPosition(440, 540 + (25 * i));
	}


	attackString.setFont(font2);
	attackString.setCharacterSize(24);
	attackString.setFillColor(sf::Color::White);
	attackString.setPosition(sf::Vector2f(window->getSize().x / 2, 0));

	info.setFont(font2);
	info.setCharacterSize(24);
	info.setFillColor(sf::Color::White);
	info.setPosition(sf::Vector2f(30, 20));

	eventString.setFont(font2);
	eventString.setCharacterSize(24);
	eventString.setFillColor(sf::Color::White);
	eventString.setString("Test");

	for (int i = 0; i < 4; i++) {
		nameText[i].setFont(font2);
		nameText[i].setCharacterSize(24);
		nameText[i].setFillColor(sf::Color::White);
		nameText[i].setPosition(sf::Vector2f(700, 530 + (i * 30)));
	}

	nameText[0].setString(mario.getName());
	nameText[1].setString(sonic.getName());
	nameText[2].setString(megaMan.getName());
	nameText[3].setString(wario.getName());


	if (!font1.loadFromFile("font/arial.ttf")) {
		std::cout << "Error loading the font. " << std::endl;
	}
	if (!font2.loadFromFile("font/trebuc.ttf")) {
		std::cout << "Error loading the font. " << std::endl;
		//Trebuchet MS
	}

	for (int i = 0; i < 3; i++) {
		BattleOptions[i].setFont(font2);
		switch (i + 1) {
		case 1:
			BattleOptions[i].setString("Attack");
			break;
		case 2:
			BattleOptions[i].setString("Sp. Attack");
			break;
		case 3:
			BattleOptions[i].setString("Item");
			break;
		}
		BattleOptions[i].setFillColor(sf::Color::White);
		BattleOptions[i].setCharacterSize(25);
		BattleOptions[i].setPosition(140, 540 + (25 * i));
	}

	background.loadFromFile("gfx/battle bg.png");
	theme.setSize(sf::Vector2f(1200, 676));
	theme.setPosition(sf::Vector2f(0, -1));
	theme.setTexture(&background);


	goomboss.setSize(sf::Vector2f(200, 232));
	goomboss.setCollisionBox(sf::FloatRect(0, 0, 200, 232));
	goomboss.setPosition(sf::Vector2f(800, 200));
	goomboss.setOriginalPos(sf::Vector2f(800, 200));
	goomboss.setTarget(sf::Vector2f(0, 0));
	goomboss.setTexture(&goombossTexture);

	goombossStats.setPosition(sf::Vector2f(850, 10));
	goombossStats.setCharacterSize(24);
	goombossStats.setFillColor(sf::Color::White);
	goombossStats.setFont(font2);

	audio->addMusic("sfx/Battle Music.flac", "Battle Theme");
	audio->addMusic("sfx/Super Mario Advance - Slot Machine Win.flac", "Victory");
	audio->addMusic("sfx/Boss Theme (Gill's theme from Street Fighter III Third Strike).flac", "Boss Theme");

	audio->addSound("sfx/Bowser's Letter.flac", "Defeat");
	audio->addSound("sfx/Undertale Healing Sound.flac", "Healing");
	audio->addSound("sfx/Punch Sound Effect.flac", "Hit");
	audio->addSound("sfx/Final Fantasy 7 - Cursor Ready.flac", "Next Turn");
	audio->addSound("sfx/Have_a_rotten_day.wav", "Wario Attack");
	audio->addSound("sfx/YA-HOO_A.wav", "Wario Sp. Attack");
	audio->addSound("sfx/stomp.wav", "Stomp");
	audio->addSound("sfx/jump.wav", "Jump");
	audio->addSound("sfx/Hadouken.wav", "Hadouken");
	audio->addSound("sfx/fireball.wav", "Fire");
	audio->addSound("sfx/Laser Gun.flac", "Laser");
	audio->addSound("sfx/Spindash.flac", "Spindash");
	audio->addSound("sfx/Slide Tackle.flac", "Slide Tackle");

	fade.setSize(sf::Vector2f(1200, 676));
	fade.setPosition(0, -1);
	fade.setFillColor(sf::Color(0, 0, 0, 255));
	//Used for fade in and fade out transitions
}


Battle::~Battle() {

}

void Battle::handleInput(float dt) {

	if (battlePointer.getPosition().x == 810 && input->isPressed(sf::Keyboard::Enter) && battlePointer.isAlive() == true) {
		//If the player selects attack and then chooses the enemy, or if the player selects special attack, picks their special attack, and chooses the enemy
		audio->playSoundbyName("Cursor Movement");
		if (turn < 5) {
			//Killing the pointing finger temporarily once the attack has been chosen. (As it's one command per turn)
			arrow.setAlive(false);
			battlePointer.setAlive(false);
			goombas.setPlayerTurn(true);
			goombas.setPointerPos(battlePointer.getPosition());
			//Determines what goomba was chosen to be attacked by the player
			attackExecuted = true;
		}
		if (battlePointer.getMode() == "Attack") {
			//If the player chose a regular attack
				if (mario.getCurrentTurn() == true) {
					audio->playSoundbyName("Jump");
					if (bossMode == false) {
						//Player attacks the regular goomba if it's not a boss
						goombas.setTargetBox(sf::FloatRect(0, 0, 74, 100));
					}
					mario.setAttackMode(true);
					eventString.setString("Mario attacks!");
				}

				if (sonic.getCurrentTurn() == true) {
					audio->playSoundbyName("Spindash");
					if (bossMode == false) {
						goombas.setTargetBox(sf::FloatRect(0, 0, 71, 100));
					}
					sonic.setAttackMode(true);
					eventString.setString("Sonic attacks!");
				}

				if (wario.getCurrentTurn() == true) {
					audio->playSoundbyName("Wario Attack");
					if (bossMode == false) {
						goombas.setTargetBox(sf::FloatRect(0, 0, 71, 100));
					}
					wario.setAttackMode(true);
					eventString.setString("Wario attacks!");
				}
				if (megaMan.getCurrentTurn() == true) {
					audio->playSoundbyName("Laser");
					if (bossMode == false) {
						goombas.setTargetBox(sf::FloatRect(0, 0, 20, 20));
					}
					megaMan.setAttackMode(true);

					bullet.setAlive(true);
					eventString.setString("X attacks!");
				}
		}
		if (battlePointer.getMode() == "Sp. Attack") {
			//If the player chose a special attack
			spAttackOptions[0].setString("");
			info.setString("");
			textBox5.setAlive(false);
			if (mario.getCurrentTurn() == true) {
				//If mario chose the special attack
				if (bossMode == false) {
					goombas.setTargetBox(sf::FloatRect(0, 0, 30, 30));
				}
				mario.setCurrentMP(mario.getCurrentMP() - specialAttack[0]->getMPCost());
				//Taking off some MP due to the MP cost of the attack.
				mario.setAttackMode(true);
				eventString.setString("Fireball");
			}

			else if (sonic.getCurrentTurn() == true) {
				//If Sonic chose the special attack
				audio->playSoundbyName("Slide Tackle");
				sonic.setCurrentMP(sonic.getCurrentMP() - specialAttack[1]->getMPCost());
				if (bossMode == false) {
					goombas.setTargetBox(sf::FloatRect(0, 0, 71, 100));
				}
				sonic.setAttackMode(true);
				eventString.setString("Slide Tackle");
			}

			else if (wario.getCurrentTurn() == true) {
				//If Wario chose the special attack
				wario.setCurrentMP(wario.getCurrentMP() - specialAttack[3]->getMPCost());
				if (bossMode == false) {
					goombas.setTargetBox(sf::FloatRect(0, 0, 71, 100));
				}
				wario.setAttackMode(true);
				eventString.setString("Roll");
			}
			else if (megaMan.getCurrentTurn() == true) {
				//If X chose the special attack
				audio->playSoundbyName("Hadouken");
				if (bossMode == false) {
					goombas.setTargetBox(sf::FloatRect(0, 0, 30, 30));
				}
				megaMan.setCurrentMP(megaMan.getCurrentMP() - specialAttack[2]->getMPCost());
				megaMan.setAttackMode(true);
				eventString.setString("Hadouken");
			}
		}
		timeBeforeAttack = clock.getElapsedTime();
		textBox6.setAlive(true);
		//Used for any attacks that require timing before going towards the enemy
	}


	if (battlePointer.getPosition() == sf::Vector2f(100, 600) && input->isPressed(sf::Keyboard::Enter)) {
		itemString[0].setString(potion.getItemString());
		itemString[1].setString(ether.getItemString());
		itemString[2].setString(revive.getItemString());
		//Choosing an item on the menu
	}

	if (battlePointer.getMode() == "Item" && battlePointer.getPosition().x == 400) {
		//Will output information regarding each item
		if (battlePointer.getPosition().y == 550) {
			info.setString("Potion \nThis restores 300 HP.");
			textBox5.setSize(sf::Vector2f(300, 80));
		}
		else if (battlePointer.getPosition().y == 575) {
			info.setString("Ether \nThis restores 50 MP.");
			textBox5.setSize(sf::Vector2f(300, 80));
		}

		else if (battlePointer.getPosition().y == 600) {
			info.setString("Revive \nThis revives the player \nand restores 200 HP.");
			textBox5.setSize(sf::Vector2f(320, 120));
		}
		textBox5.setAlive(true);
	}

	battlePointer.setAllowed(true);

	if (battlePointer.getPosition().x == 400 && input->isPressed(sf::Keyboard::Enter) && battlePointer.getMode() == "Item")
	{
		if ((battlePointer.getPosition().y == 550)){
			if (potion.getItemCount() <= 0) {
				//Player cannot proceed to heal a character's HP due to a lack of potions
				audio->playSoundbyName("Invalid Option");
				battlePointer.setAllowed(false);
				battlePointer.setPosition(400, 550);
			}
			else {
				//Player can restore a player's HP
				chosenItem = "Potion";
				itemPoints = potion.getHP();
			}
		}

		if ((battlePointer.getPosition().y == 575)) {
			if (ether.getItemCount() <= 0) {
				//Player cannot proceed to heal a character's MP due to a lack of ethers
				audio->playSoundbyName("Invalid Option");
				battlePointer.setAllowed(false);
				battlePointer.setPosition(400, 575);
			}
			else {
				//Player can restore a player's MP
				chosenItem = "Ether";
				itemPoints = ether.getMP();
			}
		}

		if ((battlePointer.getPosition().y == 600)) {
			if (revive.getItemCount() <= 0) {
				//Player cannot proceed to resurrect and/or heal a character's HP due to a lack of revives
				audio->playSoundbyName("Invalid Option");
				battlePointer.setAllowed(false);
				battlePointer.setPosition(400, 600);
			}
			else {
				//Player can resurrect another player and/or restore some of their HP.
				chosenItem = "Revive";
				itemPoints = revive.getHP();
			}
		}
	}

	if (battlePointer.getPosition().x == 400 && input->isPressed(sf::Keyboard::Enter) && battlePointer.getMode() == "Sp. Attack") {
		//Player cannot use their special attack due to lack of MP points
		if (mario.getCurrentTurn() == true && mario.getCurrentMP() < specialAttack[0]->getMPCost()) {
			audio->playSoundbyName("Invalid Option");
			battlePointer.setAllowed(false);
			battlePointer.setPosition(400, 550);
		}
		else if (sonic.getCurrentTurn() == true && sonic.getCurrentMP() < specialAttack[1]->getMPCost()) {
			audio->playSoundbyName("Invalid Option");
			battlePointer.setAllowed(false);
			battlePointer.setPosition(400, 550);
		}
		else if (megaMan.getCurrentTurn() == true && megaMan.getCurrentMP() < specialAttack[2]->getMPCost()) {
			audio->playSoundbyName("Invalid Option");
			battlePointer.setAllowed(false);
			battlePointer.setPosition(400, 550);
		}
		else if (wario.getCurrentTurn() == true && wario.getCurrentMP() < specialAttack[3]->getMPCost()) {
			audio->playSoundbyName("Invalid Option");
			battlePointer.setAllowed(false);
			battlePointer.setPosition(400, 550);
		}
	}

	if (battlePointer.getPosition().x == 660 && input->isPressed(sf::Keyboard::Enter)) {
		//Restoring the player's HP/MP or resurrecting them.
		arrow.setAlive(false);
		battlePointer.setAlive(false);
		battlePointer.setAllowed(false);

		if (battlePointer.getPosition().y == 540 && (mario.isAlive() == true || chosenItem == "Revive")) {
			//Using an healing item on a player, only revives work when a player is dead
			//Revives can also be used as a way to restore HP as they restore 200 HP and revives someone.
			audio->playSoundbyName("Healing");
			mario.healing(chosenItem, itemPoints);
		}
		else if (battlePointer.getPosition().y == 570 && (sonic.isAlive() == true || chosenItem == "Revive")) {
			audio->playSoundbyName("Healing");
			sonic.healing(chosenItem, itemPoints);
		}
		else if (battlePointer.getPosition().y == 600 && (megaMan.isAlive() == true || chosenItem == "Revive")) {
			audio->playSoundbyName("Healing");
			megaMan.healing(chosenItem, itemPoints);
		}
		else if (battlePointer.getPosition().y == 630 && (wario.isAlive() == true || chosenItem == "Revive")) {
			audio->playSoundbyName("Healing");
			wario.healing(chosenItem, itemPoints);
		}

		if (chosenItem == "Potion") {
			potion.setItemCount(potion.getItemCount() - 1);
		}
		else if (chosenItem == "Ether") {
			ether.setItemCount(ether.getItemCount() - 1);
		}
		else if (chosenItem == "Revive") {
			revive.setItemCount(revive.getItemCount() - 1);
		}

		//Going to the next turn after healing
		if (mario.getCurrentTurn() == true) {
			mario.setCurrentTurn(false);
			turn++;
		}
		else if (sonic.getCurrentTurn() == true) {
			sonic.setCurrentTurn(false);
			turn++;
		}
		else if (megaMan.getCurrentTurn() == true) {
			megaMan.setCurrentTurn(false);
			turn++;
		}
		else if (wario.getCurrentTurn() == true) {
			wario.setCurrentTurn(false);
			turn++;
		}

		//Getting rid of the item text after healing
		itemString[0].setString("");
		itemString[1].setString("");
		itemString[2].setString("");

		info.setString("");
		textBox5.setAlive(false);
		turnOver = true;
	}

	if (battlePointer.getPosition() == sf::Vector2f(100, 575) && input->isPressed(sf::Keyboard::Enter)) {
		//When the player selects a special attack
		spAttackOptions[0].setString(specialAttack[turn - 1]->getAttackName());
		//Only one special attack at the moment due to time constraints, this will show the special attack(s) for the current player 
		info.setString(specialAttack[turn - 1]->getAttackInfo());
		//Shows the information about the special attack
		textBox5.setAlive(true);
	}

	if (battlePointer.getPosition().x == 400 && input->isPressed(sf::Keyboard::Escape)) {
		//Selecting the item or special attack option, and then going back from that option
		audio->playSoundbyName("Cursor Back");
		for (int i = 0; i < 3; i++) {
			itemString[i].setString("");
			spAttackOptions[i].setString("");
		}
		info.setString("");
		textBox5.setAlive(false);
	}
}


void Battle::update(float dt) {

	srand(time(0));
	//Changing the random number generator through time.

	currentTime = clock.getElapsedTime();
	//Current time here will be used for attacks that need timing and for fading out of the battle when it's a victory or game over.

	playerStatText[0].setString(mario.getStatText());
	playerStatText[1].setString(sonic.getStatText());
	playerStatText[2].setString(megaMan.getStatText());
	playerStatText[3].setString(wario.getStatText());

	eventString.setPosition(600 - (eventString.getLocalBounds().width / 2), 18);
	

	if (battleStarted == false) {
		//Once at 0, there is no need to change the alpha channel as 0 is the most transparent you can get.
		if (alphaChannel <= 0) {
			battleStarted = true;
		}
		//Fading into the battle
		else {
			alphaChannel = alphaChannel - (dt * 300);
			fade.setFillColor(sf::Color(0, 0, 0, static_cast<int>(alphaChannel)));
		}
	}


	if (bossMode == false) {
		//When the enemy selects "attack" or has chosen their special attack, the pointing finger can only point towards the boss text, and not move anywhere else, unless if the player hits the "escape" key
		battlePointer.setEnemyOptionLimits(goombas.getTextLimits());
		battlePointer.setSkippingEnemy2(goombas.getSkipAmount());
	}
	else {
		//Pointing finger can only move through three enemies, 
		battlePointer.setEnemyOptionLimits(sf::Vector2f(20, 20));
	}


	potion.setItemString(potion.getItemName() + ":		 x" + std::to_string(potion.getItemCount()));
	ether.setItemString(ether.getItemName() + ":		  x" + std::to_string(ether.getItemCount()));
	revive.setItemString(revive.getItemName() + ":		 x" + std::to_string(revive.getItemCount()));
	//Format: (Item name): x0

	

	for (int i = 0; i < 4; i++) {
		specialAttack[i]->setAttackInfo(specialAttack[i]->getAttackName() + ": \nThis attack uses " + std::to_string(specialAttack[i]->getMPCost()) + " MP.");
	}

	switch (turn) {
	case 1:
		//Mario's turn
		if (goombas.getTurnManager() == false || (bossMode == true && goomboss.getCurrentTurn() == false)) {
			//Start of the turn, where the goombas or boss have stopped attacking the players.
			if (mario.getCurrentTurn() == false) {
				//Activating mario's turn
				battlePointer.setMode("");
				arrow.setAlive(true);
				if (mario.isAlive()) {
					audio->playSoundbyName("Next Turn");
				}
				battlePointer.setAlive(true);
				battlePointer.setPosition(100, 550);
				attackExecuted = false;
				mario.setChosenMove("");
				turnOver = false;
			}

			mario.setCurrentTurn(true);
			arrow.setPosition(sf::Vector2f(mario.getPosition().x - mario.getSize().x, mario.getPosition().y + (mario.getSize().y / 2)));
			//Green arrow that points to mario (indicates it's his turn)

			if ((turnOver == true) && (goombas.getPlayerTurn() == false || mario.getAttackMode() == false)) {
				//Mario hitting an enemy when jumping
				if (mario.getChosenMove() == "Attack") {
					audio->playSoundbyName("Stomp");
					mario.setTarget(mario.getOriginalPos());

				}
				mario.setAttackMode(false);
				if (mario.getChosenMove() == "Sp. Attack 1") {
					//The fireball hitting the enemy
					audio->playSoundbyName("Hit");
					fireball.setPosition(300, 180);
					fireball.setTarget(sf::Vector2f(0, 0));
					fireball.setAlive(false);
					//cooldown time for this attack as Mario is preparing his fireball.
					cooldownTime = clock.getElapsedTime();
				}
				mario.setChosenMove("");
				if (mario.getPosition() == mario.getOriginalPos() && currentTime - cooldownTime > sf::seconds(1)) {
					//Small cooldown after Mario's fireball attack in order to fix a bug where it doesn't look like the enemy was hit properly. (Bug occurs if everyone except Mario is dead)
					//Ending mario's turn
					mario.setCurrentTurn(false);
					textBox6.setAlive(false);
					mario.setTarget(sf::Vector2f(0, 0));

					//If all enemies are defeated after sonic's turn, it will go straight to the victory part.
					if (mario.isWinning() == true) {
						turn = 6;
					}
					else {
						turn++;
					}
				}
				
				
			}
			//Skip mario's turn when he is dead.
			if (mario.isAlive() == false) {
				mario.setCurrentTurn(false);
				turnOver = true;
				turn++;
			}

			if ((goombas.getTargetPos() != sf::Vector2f(0, 0) || mario.getAttackMode() == true) && attackExecuted == true) {

				if (bossMode == false) {
					//Mario choosing an attack and the battle is not a boss.
					mario.setTarget(goombas.getTargetPos());
					goombas.setEnemyTargetPos(mario.getPosition());
					// Enemy target pos here means the thing that will attack the goomba, in this case, mario himself.

					if (battlePointer.getMode() == "Attack") {
						//Mario jumping towards the goomba.
						mario.setChosenMove("Attack");
						goombas.setTargetDmg(mario.attacking(goombas.getTargetDef(), 0));
					}
					else if (battlePointer.getMode() == "Sp. Attack") {
						//Mario choosing to shoot a fireball towards the goomba
						mario.setChosenMove("Sp. Attack 1");
						if (currentTime - timeBeforeAttack > sf::seconds(0.3)) {
							//Fireball appears after a bit of time
							fireball.setAlive(true);
						}
						if (currentTime - timeBeforeAttack > sf::seconds(0.5)) {
							//Fireball shoots towards enemy after charging up
							if (fireball.getTarget() != goombas.getTargetPos()) {
								fireball.setTarget(goombas.getTargetPos());
								audio->playSoundbyName("Fire");
							}
						}
						else {
							fireball.setTarget(sf::Vector2f(0, 0));
						}
						goombas.setEnemyTargetPos(fireball.getPosition());
						goombas.setTargetDmg(mario.attacking(goombas.getTargetDef(), specialAttack[0]->getAttackPower()));
						//The fireball will be the thing that attacks the goomba.
					}
				}

				else {
					//Mario choosing an attack and the battle is a boss.
					if (battlePointer.getMode() == "Attack") {
						//Mario jumping towards goomboss
						mario.setTarget(sf::Vector2f(goomboss.getPosition().x + (goomboss.getSize().x / 2), goomboss.getPosition().y));
						mario.setChosenMove("Attack");
						damage = mario.attacking(goomboss.getDef(), 0);
					}
					else if (battlePointer.getMode() == "Sp. Attack") {
						//Mario shooting a fireball towards goomboss
						mario.setChosenMove("Sp. Attack 1");
						damage = mario.attacking(goomboss.getDef(), specialAttack[0]->getAttackPower());
						if (currentTime - timeBeforeAttack > sf::seconds(0.3)) {
							//Fireball appears after a bit of time
							fireball.setAlive(true);
						}
						if (currentTime - timeBeforeAttack > sf::seconds(0.5)) {
							//Fireball shoots towards enemy after charging up
							if (fireball.getTarget() != sf::Vector2f(goomboss.getPosition().x + (goomboss.getSize().x / 2) - 50, (goomboss.getPosition().y + (goomboss.getSize().y / 2)))) {
								audio->playSoundbyName("Fire");
							}
							fireball.setTarget(sf::Vector2f(goomboss.getPosition().x + (goomboss.getSize().x / 2) - 50, (goomboss.getPosition().y + (goomboss.getSize().y / 2))));
						}
						else {
							fireball.setTarget(sf::Vector2f(0, 0));
						}

					}
				}
				//This activates once the player begins to attack an enemy.
				turnOver = true;
			}

		}
		break;
	case 2:
		//Sonic's turn
		if (mario.getCurrentTurn() == false) {
			//Start of the turn, when mario has finished attacking
			if (sonic.getCurrentTurn() == false) {
				//Activating sonic's turn
				battlePointer.setMode("");
				arrow.setAlive(true);
				if (sonic.isAlive()) {
					audio->playSoundbyName("Next Turn");
				}
				battlePointer.setAlive(true);
				battlePointer.setPosition(100, 550);
				turnOver = false;
				sonic.setChosenMove("");
				attackExecuted = false;
			}

			sonic.setCurrentTurn(true);
			arrow.setPosition(sf::Vector2f(sonic.getPosition().x - sonic.getSize().x, sonic.getPosition().y + (sonic.getSize().y / 2)));
			//Green arrow that points to Sonic (indicates it's his turn)

			if ((turnOver == true) && (goombas.getPlayerTurn() == false || sonic.getAttackMode() == false)) {
				//Sonic hitting an enemy, regardless of attack (as both of his attacks are moving towards the enemy)
				if (sonic.getTarget() != sonic.getOriginalPos()) {
					audio->playSoundbyName("Hit");
					sonic.setTarget(sonic.getOriginalPos());
				}
				if (sonic.getPosition() == sonic.getOriginalPos()) {
					//Ending sonic's turn
					sonic.setTarget(sf::Vector2f(0, 0));
					sonic.setCurrentTurn(false);
					sonic.setAttackMode(false);
					textBox6.setAlive(false);

					//If all enemies are defeated after sonic's turn, it will go straight to the victory part.
					if (sonic.isWinning() == true) {
						turn = 6;
					}
					else {
						turn++;
					}
				}
			}

			if ((goombas.getTargetPos() != sf::Vector2f(0, 0) || sonic.getAttackMode() == true) && attackExecuted == true) {
				//After sonic has chosen to attack the enemy
				if (bossMode == false) {
					if (battlePointer.getMode() == "Attack") {
						//If sonic chose a regular attack, and if it's not a boss battle
						if (currentTime - timeBeforeAttack > sf::seconds(2)) {
							//After charging up the attack, sonic will move towards the enemy
							sonic.setTarget(goombas.getTargetPos());
							goombas.setTargetDmg(sonic.attacking(goombas.getTargetDef(), 0));
						}
						sonic.setChosenMove("Attack");
					}
					else if (battlePointer.getMode() == "Sp. Attack") {
						//If sonic chose a special attack
						sonic.setTarget(goombas.getTargetPos());
						goombas.setTargetDmg(sonic.attacking(goombas.getTargetDef(), specialAttack[1]->getAttackPower()));
						sonic.setChosenMove("Sp. Attack 1");
					}
					goombas.setEnemyTargetPos(sonic.getPosition());
				}
				else {
					if (battlePointer.getMode() == "Attack") {
						//If sonic chose a regular attack, and it is a boss battle
						if (currentTime - timeBeforeAttack > sf::seconds(2)) {
							//After charging up the attack, sonic will move towards the enemy
							sonic.setTarget(sf::Vector2f(goomboss.getPosition().x, goomboss.getPosition().y + (goomboss.getPosition().y / 2)));
							damage = sonic.attacking(goomboss.getDef(), 0);
						}
						sonic.setChosenMove("Attack");
					}
					else if (battlePointer.getMode() == "Sp. Attack") {
						sonic.setTarget(sf::Vector2f(goomboss.getPosition().x, goomboss.getPosition().y + (goomboss.getPosition().y / 2)));
						damage = sonic.attacking(goomboss.getDef(), specialAttack[1]->getAttackPower());
						sonic.setChosenMove("Sp. Attack 1");

					}
				}
				//This activates once the player begins to attack an enemy.
				turnOver = true;
			}

			//Skip Sonic's turn when he is dead.
			if (sonic.isAlive() == false) {
				sonic.setCurrentTurn(false);
				turnOver = true;
				turn++;
			}
		}
		break;
	case 3:
		//X's turn
		if (sonic.getCurrentTurn() == false) {
			//Start of the turn, when Sonic has finished attacking
			if (megaMan.getCurrentTurn() == false) {
				//Activating Mega Man's turn
				battlePointer.setMode("");
				arrow.setAlive(true);
				if (megaMan.isAlive()) {
					audio->playSoundbyName("Next Turn");
				}
				battlePointer.setAlive(true);
				battlePointer.setPosition(100, 550);
				turnOver = false;
				attackExecuted = false;
			}

			megaMan.setCurrentTurn(true);
			arrow.setPosition(sf::Vector2f(megaMan.getPosition().x - megaMan.getSize().x, megaMan.getPosition().y + (megaMan.getSize().y / 2)));
			//Green arrow that points to Mega Man (indicates it's his turn)

			if (turnOver == true && (goombas.getPlayerTurn() == false || megaMan.getAttackMode() == false)) {
				//Mega man's bullet or hadouken attacking an enemy.
				megaMan.setPosition(megaMan.getOriginalPos());
				megaMan.setAttackMode(false);

				if (bullet.isAlive() || hadouken.isAlive()) {
					//Once the bullet or hadouken has attacked the enemy, we will kill the wave or bullet as it has hit the enemy.
					audio->playSoundbyName("Hit");
					cooldownTime = clock.getElapsedTime();
					bullet.setPosition(332, 344);
					bullet.setAlive(false);
					bullet.setTarget(sf::Vector2f(0, 0));
					megaMan.setChosenMove("");
					hadouken.setPosition(332, 344);
					hadouken.setAlive(false);
					hadouken.setTarget(sf::Vector2f(0, 0));
					textBox6.setAlive(false);
				}
				
				if (currentTime - cooldownTime > sf::seconds(1)) {
					//Small cooldown after mega man's attack in order to fix a bug where it doesn't look like the enemy was hit properly. (Bug occurs if wario is dead)
					if (megaMan.isWinning() == true) {
						//If all the enemies in the battle are dead, mega man's attack will skip.
						megaMan.setCurrentTurn(false);
						megaMan.setAttackMode(false);
						turn = 6;
					}
					else {
						megaMan.setCurrentTurn(false);
						turn++;
					}
				}

			}
			//Mega man's turn will skip completely if he is dead.
			if (megaMan.isAlive() == false) {
				megaMan.setCurrentTurn(false);
				turnOver = true;
				turn++;
			}

			if ((goombas.getTargetPos() != sf::Vector2f(0, 0) || megaMan.getAttackMode() == true) && attackExecuted == true) {

				if (bossMode == false) {
					if (battlePointer.getMode() == "Attack") {
						//If the player chose a regular attack for mega man x and it's not a boss fight
						bullet.setTarget(sf::Vector2f(goombas.getTargetPos().x + 50, goombas.getTargetPos().y + 25));
						goombas.setEnemyTargetPos(bullet.getPosition());
						goombas.setTargetDmg(megaMan.attacking(goombas.getTargetDef(), 0));
					}
					else if (battlePointer.getMode() == "Sp. Attack") {
						//If the player chose a special attack for mega man x (In this case, hadouken as there is only one special attack)
						if (currentTime - timeBeforeAttack > sf::seconds(0.5)) {
							//Hadouken fully charged up, going towards the enemy
							hadouken.setAlive(true);
							hadouken.setTarget(sf::Vector2f(goombas.getTargetPos().x + 50, goombas.getTargetPos().y));
						}
						megaMan.setChosenMove("Sp. Attack 1");
						//Enemy target position is the thing that attacks the enemy, in this case, the hadouken wave.
						goombas.setEnemyTargetPos(hadouken.getPosition());
						goombas.setTargetDmg(megaMan.attacking(goombas.getTargetDef(), specialAttack[2]->getAttackPower()));;
					}
				}
				else {
					//If it's not a boss fight
					if (battlePointer.getMode() == "Attack") {
						//If the player chose a regular attack for mega man x
						bullet.setTarget(sf::Vector2f(goomboss.getPosition().x + (goomboss.getSize().x / 2) - 50, (goomboss.getPosition().y + (goomboss.getSize().y / 2))));
						damage = megaMan.attacking(goomboss.getDef(), 0);
					}
					else if (battlePointer.getMode() == "Sp. Attack") {
						//If the player chose a special attack for mega man x (In this case, hadouken as there is only one special attack)
						megaMan.setChosenMove("Sp. Attack 1");
						if (currentTime - timeBeforeAttack > sf::seconds(0.5)) {
							//Hadouken fully charged up, going towards the enemy
							hadouken.setAlive(true);
							hadouken.setTarget(sf::Vector2f(goomboss.getPosition().x + (goomboss.getSize().x / 2) - 50, (goomboss.getPosition().y + (goomboss.getSize().y / 2))));
						}
						
						damage = megaMan.attacking(goomboss.getDef(), specialAttack[2]->getAttackPower());
					}
				}
				//This activates once the player begins to attack an enemy.
				turnOver = true;

			}
			break;
	case 4:
		if (megaMan.getCurrentTurn() == false) {
			//Start of the turn, when Mega Man X has finished attacking
			if (wario.getCurrentTurn() == false) {
				//Activating Wario's turn
				battlePointer.setMode("");
				arrow.setAlive(true);
				if (wario.isAlive()) {
					audio->playSoundbyName("Next Turn");
				}
				wario.setTarget(sf::Vector2f(0, 0));
				battlePointer.setAlive(true);
				attackExecuted = false;
				battlePointer.setPosition(100, 550);
				turnOver = false;
				wario.setChosenMove("");
			}

			wario.setCurrentTurn(true);
			arrow.setPosition(sf::Vector2f(wario.getPosition().x - wario.getSize().x, wario.getPosition().y + (wario.getSize().y / 2)));
			//Green arrow that points to Wario (indicates it's his turn)

			if ((turnOver == true) && (goombas.getPlayerTurn() == false || wario.getAttackMode() == false)) {
				//Once wario has hit the enemy, he will begin to head back to his original position
				if (wario.getTarget() != wario.getOriginalPos()) {
					//Sound plays when wario attacks the enemy, and he goes back to his original starting position
					wario.setTarget(wario.getOriginalPos());
					audio->playSoundbyName("Hit");
				}
				if (wario.getPosition() == wario.getOriginalPos()) {
					//End of wario's turn
					wario.setCurrentTurn(false);
					wario.setChosenMove("");
					wario.setAttackMode(false);
					wario.setTarget(sf::Vector2f(0, 0));
					arrow.setAlive(false);
					battlePointer.setAlive(false);
					textBox6.setAlive(false);

					if (wario.isWinning() == true) {
						//Skip other turns if all the enemies are defeated
						turn = 6;
					}
					else {
						turn++;
					}
				}
			}

			if (wario.isAlive() == false) {
				//Skip wario's turn if he is dead
				wario.setCurrentTurn(false);
				turnOver = true;
				turn++;
			}

			if ((goombas.getTargetPos() != sf::Vector2f(0, 0) || wario.getAttackMode() == true) && attackExecuted == true) {
				//If the player chose a regular attack for Wario and it's not a boss fight
				if (bossMode == false) {
					if (battlePointer.getMode() == "Attack") {
						wario.setChosenMove("Attack");
						goombas.setTargetDmg(wario.attacking(goombas.getTargetDef(), 0));
						wario.setTarget(goombas.getTargetPos());
					}
					else {
						//If the player chose a special attack for wario
						wario.setChosenMove("Sp. Attack 1");
						goombas.setTargetDmg(wario.attacking(goombas.getTargetDef(), specialAttack[3]->getAttackPower()));
						if (currentTime - timeBeforeAttack > sf::seconds(1.5)) {
							//Wario will roll towards the enemy after charging up
							if (wario.getTarget() != goombas.getTargetPos() && wario.getTarget() != wario.getOriginalPos()) {
								audio->playSoundbyName("Wario Sp. Attack");
							}
							wario.setTarget(goombas.getTargetPos());
						}
						else {
							//Wario will charge up while staying still. (Condition in wario class where is no movement if the target is 0)
							wario.setTarget(sf::Vector2f(0, 0));
						}
					}
					goombas.setEnemyTargetPos(wario.getPosition());
					//Thing that attacks the goomba here is wario
				}

				else {
					if (battlePointer.getMode() == "Attack") {
						//Choosing a regular attack and battle is a boss fight
						wario.setChosenMove("Attack");
						damage = wario.attacking(goomboss.getDef(), 0);
						wario.setTarget(sf::Vector2f(goomboss.getPosition().x, goomboss.getPosition().y + (goomboss.getPosition().y / 2)));
					}
					else {
						wario.setChosenMove("Sp. Attack 1");
						//Choosing a special attack and battle is a boss fight
						damage = wario.attacking(goomboss.getDef(), specialAttack[3]->getAttackPower());
						if (currentTime - timeBeforeAttack > sf::seconds(1.5)) {
							//Wario will roll towards the enemy after charging up
							if (wario.getTarget() != sf::Vector2f(goomboss.getPosition().x, goomboss.getPosition().y + (goomboss.getPosition().y / 2)) && wario.getTarget() != wario.getOriginalPos()) {
								audio->playSoundbyName("Wario Sp. Attack");
							}
							wario.setTarget(sf::Vector2f(goomboss.getPosition().x, goomboss.getPosition().y + (goomboss.getPosition().y / 2)));
						}
						else {
							//Wario will charge up while staying still. (Condition in wario class where is no movement if the target is 0)
							wario.setTarget(sf::Vector2f(0, 0));
						}
					}
				}
				//This activates once the player begins to attack an enemy.
				turnOver = true;
			}
		}
		break;
	case 5:
		if (bossMode == false) {
			//If the battle is a boss fight
			if (goombas.isSequenceDone() == true) {
				//If the goombas have finished attacking
				goombas.setTurnManager(false);
				goombas.setSequenceDone(false);
				timeBeforeAttack = clock.getElapsedTime();
				turnOver = false;
				textBox6.setAlive(false);
			}
			if (wario.getCurrentTurn() == false && turn != 1 && turnOver == true) {
				//If wario's turn is finished, the goombas attacking sequence will activate
				attackExecuted = true;
				goombas.setTurnManager(true);
				goombas.setSequenceDone(false);
				battlePointer.setAlive(false);
				arrow.setAlive(false);
				textBox6.setAlive(true);
				eventString.setString("Goombas attack!");
			}

			if (currentTime - timeBeforeAttack > sf::seconds(1) && goombas.getTurnManager() == false) {
				//Here we have a 1 second cooldown after the goombas have attacked so that Mario doesn't miss jumping the third goomba if he attacks it quickly after.
				turn = 1;
				battlePointer.setAlive(true);
			}
		}
		else {
			//If the battle is not a boss fight
			if (wario.getCurrentTurn() == false && goomboss.getCurrentTurn() == false) {
				//If wario's turn is finished, the goomboss attacking sequence will activate
				goomboss.setCurrentTurn(true);
				goomboss.setAttackMode(true);
				battlePointer.setAlive(false);
				arrow.setAlive(false);
				goomboss.setTargettedPlayer(1 + rand() % 4);
				textBox6.setAlive(true);
				eventString.setString("Goomboss attacks!");
			}

			if (goomboss.getAttackMode() == false && (goomboss.getPosition() == goomboss.getOriginalPos())) {
				//If the goomboss has finished attacking
				goomboss.setCurrentTurn(false);
				turn = 1;
				textBox6.setAlive(false);
			}

		}
		break;
		}
	}

	if (!mario.isAlive() && !sonic.isAlive() && !megaMan.isAlive() && !wario.isAlive()) {
		//If all the players have died, the game is over.
		//goombas.setSequenceDone(true);
		turnOver = false;
		if (playersDead == false && (goombas.getTurnManager() == true || goomboss.getCurrentTurn() == false)) {
			//Here the goombas will stop attacking any players as they are all dead.
			goombas.setTargetPos(sf::Vector2f(0, 0));
			goombas.setTurnManager(false);
			audio->stopAllMusic();
			audio->playSoundbyName("Defeat");
			transitionTime = clock.getElapsedTime();
			textBox6.setAlive(true);
			eventString.setString("Defeat...");
			turn = 6;
			//Time before going from the defeated state to the game over screen
			playersDead = true;
		}
		if (currentTime - transitionTime > sf::seconds(1) && (bossMode == false || goomboss.getCurrentTurn() == false)) {
			//Fading out of the battle after one second
			if (alphaChannel <= 255) {
				alphaChannel = alphaChannel + (dt * 300);
				fade.setFillColor(sf::Color(0, 0, 0, static_cast<int>(alphaChannel)));
			}
		}
		//Somehow stop the battle and bring a game over screen
		if (currentTime - transitionTime > sf::seconds(3.5) && (bossMode == false || goomboss.getCurrentTurn() == false)) {
			//After this time, the game over screen will activate.
			battleStarted = false;
			audio->playSoundbyName("Game Over");
			gameState->setCurrentState(State::GAME_OVER);
		}
	}
		mario.update(dt);
		sonic.update(dt);
		megaMan.update(dt);
		wario.update(dt);

		bullet.update(dt);
		fireball.update(dt);
		hadouken.update(dt);

		battlePointer.setInput(input);
		battlePointer.handleInput(dt, audio);
		battlePointer.update(dt);
		battlePointer.setAllowed(true);

		if (Collision::checkBoundingBox(&mario, &goomboss)) {
			//Collision detection between mario and goomboss
			if (mario.getCurrentTurn() == true && mario.getAttackMode() == true) {
				//When it's mario's turn, the goomboss will take damage
				goomboss.setCurrentHP(goomboss.getCurrentHP() - damage);
				goomboss.setAttacked(true);
				mario.setAttackMode(false);
			}

			else if (goomboss.getCurrentTurn() == true && goomboss.getAttackMode() == true && goomboss.getTargettedPlayer() == 1) {
				//When it's goomboss's turn, mario will take damage
				audio->playSoundbyName("Hit");
				mario.setCurrentHP(mario.getCurrentHP() - damage);
				mario.setAttacked(true);
				goomboss.setTarget(goomboss.getOriginalPos());
				goomboss.setAttackMode(false);
			}

		}

		if (Collision::checkBoundingBox(&sonic, &goomboss)) {
			//Collision detection between sonic and goomboss
			if (sonic.getCurrentTurn() == true && sonic.getAttackMode() == true) {
				//When it's Sonic's turn, the goomboss will take damage
				goomboss.setCurrentHP(goomboss.getCurrentHP() - damage);
				goomboss.setAttacked(true);
				sonic.setAttackMode(false);
			}
			else if (goomboss.getCurrentTurn() == true && goomboss.getAttackMode() == true && goomboss.getTargettedPlayer() == 2) {
				//When it's goomboss's turn, sonic will take damage
				audio->playSoundbyName("Hit");
				sonic.setCurrentHP(sonic.getCurrentHP() - damage);
				sonic.setAttacked(true);
				goomboss.setTarget(goomboss.getOriginalPos());
				goomboss.setAttackMode(false);
			}
		}

		if (Collision::checkBoundingBox(&wario, &goomboss)) {
			if (wario.getCurrentTurn() == true && wario.getAttackMode() == true) {
				//When it's Wario's turn, the goomboss will take damage
				goomboss.setCurrentHP(goomboss.getCurrentHP() - damage);
				goomboss.setAttacked(true);
				wario.setAttackMode(false);
			}
			else if (goomboss.getCurrentTurn() == true && goomboss.getAttackMode() == true && goomboss.getTargettedPlayer() == 4) {
				//When it's goomboss's turn, wario will take damage
				audio->playSoundbyName("Hit");
				wario.setCurrentHP(wario.getCurrentHP() - damage);
				wario.setAttacked(true);
				goomboss.setTarget(goomboss.getOriginalPos());
				goomboss.setAttackMode(false);
			}
		}

		if (Collision::checkBoundingBox(&megaMan, &goomboss)) {
			if (goomboss.getCurrentTurn() == true && goomboss.getAttackMode() == true && goomboss.getTargettedPlayer() == 3) {
				//Mega Man taking damage from Goomboss
				audio->playSoundbyName("Hit");
				megaMan.setCurrentHP(megaMan.getCurrentHP() - damage);
				megaMan.setAttacked(true);
				goomboss.setTarget(goomboss.getOriginalPos());
				goomboss.setAttackMode(false);
			}
		}

		if (fireball.getPosition() == fireball.getTarget() && (mario.getAttackMode() == true)) {
			//When mario's fireball hits goomboss
			goomboss.setCurrentHP(goomboss.getCurrentHP() - damage);
			goomboss.setAttacked(true);
			mario.setAttackMode(false);
		}

		if (bullet.getPosition() == bullet.getTarget() && (megaMan.getAttackMode() == true)) {
			//When Mega Man X's bullet hits goomboss
			goomboss.setCurrentHP(goomboss.getCurrentHP() - damage);
			goomboss.setAttacked(true);
			megaMan.setAttackMode(false);
		}


		if (hadouken.getPosition() == hadouken.getTarget() && (megaMan.getAttackMode() == true)) {
			//When Mega Man X's hadouken hits goomboss
			goomboss.setCurrentHP(goomboss.getCurrentHP() - damage);
			goomboss.setAttacked(true);
			megaMan.setAttackMode(false);
		}


		if (bossMode == false) {
			//Updating the goombas when there is no boss fight
			goombas.setPointerPos(battlePointer.getPosition());
			goombas.update(dt);
			goombas.spawn();
		}
		else {
			//Updating goomboss when it is a boss fight
			goomboss.update(dt);
			goombossStats.setString(goomboss.getStatText());
		}


		if (goombas.getTurnManager() == true) {
			//If it is the goomba's turn to attack
			switch (goombas.getChosenPlayer()) {
			//Goomba will randomly pick a player here (See goombamanager class)
			case 1:
				if (mario.isAlive()) {
					//Goomba will target Mario when he is alive
					goombas.setTargetDef(mario.getDef());
					//Allowing the goomba to have access to Mario's defense
					goombas.setTargetBox(sf::FloatRect(0, 0, mario.getSize().x, mario.getSize().y));
					//Allowing the goomba to have access to Mario's collision box
					goombas.setTargetPos(mario.getPosition());
					//Allowing the goomba to know where mario's current position is at
				}
				else {
					//If mario is dead, the goomba will pick another player instead.
					goombas.setPlayerChosen(false);
				}
				if (goombas.isAttackHit() == true) {
					//Collision for goomba and mario, when it is the goomba's turn, therefore mario takes damage
					audio->playSoundbyName("Hit");
					mario.setCurrentHP(mario.getCurrentHP() - goombas.getDamage());
					mario.setAttacked(true);
					goombas.setAttackHit(false);
					goombas.setDamageTaken(true);
					
				}
				break;
			case 2:
				if (sonic.isAlive()) {
					//Goomba will target Sonic when he is alive
					goombas.setTargetDef(sonic.getDef());
					//Allowing the goomba to have access to Sonic's defense
					goombas.setTargetBox(sf::FloatRect(0, 0, sonic.getSize().x, sonic.getSize().y));
					//Allowing the goomba to have access to Sonic's collision box
					goombas.setTargetPos(sonic.getPosition());
					//Allowing the goomba to know where Sonic's current position is at
				}
				else {
					//If sonic is dead, the goomba will pick another player instead.
					goombas.setPlayerChosen(false);
				}
				if (goombas.isAttackHit() == true) {
					//Collision for goomba and Sonic when it is the goomba's turn, therefore Sonic takes damage
					audio->playSoundbyName("Hit");
					sonic.setCurrentHP(sonic.getCurrentHP() - goombas.getDamage());
					sonic.setAttacked(true);
					goombas.setAttackHit(false);
					goombas.setDamageTaken(true);
				}
				break;
			case 3:
				//Goomba will target Mega Man X when he is alive
				if (megaMan.isAlive()) {
					goombas.setTargetDef(megaMan.getDef());
					//Allowing the goomba to have access to Mega Man X's defense
					goombas.setTargetBox(sf::FloatRect(0, 0, megaMan.getSize().x, megaMan.getSize().y));
					//Allowing the goomba to have access to Mega Man X's collision box
					goombas.setTargetPos(megaMan.getPosition());
					//Allowing the goomba to know where Mega Man X's current position is at
				}
				else {
					//If Mega Man X is dead, the goomba will pick another player instead.
					goombas.setPlayerChosen(false);
				}
				if (goombas.isAttackHit() == true) {
					//Collision for goomba and Mega Man X when it is the goomba's turn, therefore Mega Man X takes damage
					audio->playSoundbyName("Hit");
					megaMan.setCurrentHP(megaMan.getCurrentHP() - goombas.getDamage());
					megaMan.setAttacked(true);
					goombas.setAttackHit(false);
					goombas.setDamageTaken(true);

				}
				break;
			case 4:
				//Goomba will target Wario when he is alive
				if (wario.isAlive()) {
					goombas.setTargetDef(wario.getDef());
					//Allowing the goomba to have access to Wario's defense
					goombas.setTargetBox(sf::FloatRect(0, 0, wario.getSize().x, wario.getSize().y));
					//Allowing the goomba to have access to Wario's collision box
					goombas.setTargetPos(wario.getPosition());
					//Allowing the goomba to know where Wario's current position is at
				}
				else {
					//If Wario is dead, the goomba will pick another player instead.
					goombas.setPlayerChosen(false);
				}
				if (goombas.isAttackHit() == true) {
					//Collision for goomba and Wario when it is the goomba's turn, therefore Wario takes damage
					audio->playSoundbyName("Hit");
					wario.setCurrentHP(wario.getCurrentHP() - goombas.getDamage());
					wario.setAttacked(true);
					goombas.setAttackHit(false);
					goombas.setDamageTaken(true);

				}
				break;
			}
			//When the last goomba has attacked and is back to its original position, it will be Mario's turn
			if (goombas.getGoombasDone() == true) {
				turn = 1;
			}
		}

		if ((goombas.getGoombasDead() == true && bossMode == false) || (!goomboss.isAlive() && bossMode == true)) {
			//When all the enemies in the battle are dead.
			if (mario.getTarget() == sf::Vector2f(0, 0) && sonic.getTarget() == sf::Vector2f(0, 0) && wario.getTarget() == sf::Vector2f(0, 0)) {
				//Victory state only activates once these characters are properly back to their original positions. (Reminder: Characters do not move if their target is set to (0 , 0)
				if (mario.isWinning() == false) {
					//victory mode activates
					transitionTime = clock.getElapsedTime();
					audio->playMusicbyName("Victory");
					turn = 6;

					//At the end of the battle, the player gets a random reward and if it's not a boss fight.
					if (bossMode == false) {
						int randomReward = 1 + rand() % 4;

						switch (randomReward) {
						case 1:
							//Reward is a potion
							potion.setItemCount(potion.getItemCount() + 1);
							eventString.setString("Got a potion!");
							break;
						case 2:
							//Reward is an ether
							ether.setItemCount(ether.getItemCount() + 1);
							eventString.setString("Got an ether!");
							break;
						case 3:
							//Reward is a revive
							revive.setItemCount(revive.getItemCount() + 1);
							eventString.setString("Got a revive!");
							break;
						case 4:
							//Reward is fully healing all party members
							mario.setCurrentHP(mario.getMaxHP());
							sonic.setCurrentHP(sonic.getMaxHP());
							megaMan.setCurrentHP(megaMan.getMaxHP());
							wario.setCurrentHP(wario.getMaxHP());

							mario.setCurrentMP(mario.getMaxMP());
							sonic.setCurrentMP(sonic.getMaxMP());
							megaMan.setCurrentMP(megaMan.getMaxMP());
							wario.setCurrentMP(wario.getMaxMP());
							
							eventString.setString("All characters healed!");
							audio->playSoundbyName("Healing");
							break;
						}
					}
					else {
						eventString.setString("Goomboss is defeated!");
					}
					textBox6.setAlive(true);

				}
				mario.setWinning(true);
				sonic.setWinning(true);
				megaMan.setWinning(true);
				wario.setWinning(true);

				battlePointer.setAlive(false);
				arrow.setAlive(false);

				attackExecuted = true;

				mario.setCurrentTurn(false);
				sonic.setCurrentTurn(false);
				megaMan.setCurrentTurn(false);
				wario.setCurrentTurn(false);

				if (currentTime - transitionTime > sf::seconds(2)) {
					//Battle will start to fade out after 2 seconds
					if (alphaChannel <= 255) {
						alphaChannel = alphaChannel + (dt * 300);
						fade.setFillColor(sf::Color(0, 0, 0, static_cast<int>(alphaChannel)));
					}
				}

				if (currentTime - transitionTime > sf::seconds(3)) {
					//After three seconds the game state will change
					if (bossMode == false) {
						//Player goes back to where they were before going into a battle if it wasn't a boss fight
						gameState->setCurrentState(State::OVERWORLD);
						audio->playMusicbyName("Overworld Music");
					}
					else {
						//The game will end here if the battle was a boss fight
						gameState->setCurrentState(State::END);
						audio->playMusicbyName("End Music");
					}
					if (bossMode == false) {
						//Allows goombas to respawn in the next battle if the current battle was not a boss fight, and they will only respawn if the next battle is NOT a boss fight.
						goombas.setGoombasSpawned(false);
						goombas.setGoombasDead(false);
					}

					//Resetting everyone's states before the battle started in preparation for the next
					mario.setWinning(false);
					sonic.setWinning(false);
					megaMan.setWinning(false);
					wario.setWinning(false);

					sonic.setPosition(sonic.getOriginalPos());
					megaMan.setPosition(megaMan.getOriginalPos());

					turn = 1;
					//Mario will always go first in every battle.
					//Turn order: Mario, Sonic, Mega Man X, Wario, Goombas 1-3/Goomboss
					attackExecuted = false;
					battleStarted = false;
					//To allow the battle to fade in when this game state is activated again.

					textBox6.setAlive(false);
				}
			}
		}


		if (goomboss.getCurrentTurn() == true && goomboss.getAttackMode() == true) {
			//Goomboss choosing what player to attack
			switch (goomboss.getTargettedPlayer()) {
			case 1:
				if (mario.isAlive() == false) {
					//Goomboss will attack another player if it chose Mario and he is dead
					goomboss.setTargettedPlayer(2 + rand() % 3);
				}
				else {
					//Goomboss targetting mario
					goomboss.setTarget(mario.getPosition());
					damage = goomboss.attacking(mario.getDef());
				}
				break;
			case 2:
				if (sonic.isAlive() == false) {
					//Goomboss will attack another player if it chose Sonic and he is dead
					goomboss.setTargettedPlayer(2 + rand() % 3);
					if (goomboss.getTargettedPlayer() == 2) {
						//To prevent sonic from being chosen when it tries to choose another player.
						goomboss.setTargettedPlayer(goomboss.getTargettedPlayer() - 1);
					}
				}
				else {
					//Goomboss targetting Sonic
					goomboss.setTarget(sonic.getPosition());
					damage = goomboss.attacking(sonic.getDef());
				}
				break;
			case 3:
				if (megaMan.isAlive() == false) {
					//Goomboss will attack another player if it chose Mega Man X and he is dead
					goomboss.setTargettedPlayer(rand() % 3);

					if (goomboss.getTargettedPlayer() == 0) {
						//Since the rng is between 0-2, wario will be 0 in this case. (To prevent the goomboss from targetting X when he is dead)
						goomboss.setTargettedPlayer(goomboss.getTargettedPlayer() + 4);
					}
				}
				else {
					//Goomboss targetting Mega Man X
					goomboss.setTarget(megaMan.getPosition());
					damage = goomboss.attacking(megaMan.getDef());
				}
				break;
			case 4:
				if (wario.isAlive() == false) {
					//Goomboss will attack another player if it chose Wario and he is dead
					goomboss.setTargettedPlayer(1 + rand() % 3);
				}
				else {
					//Goomboss targetting Wario
					goomboss.setTarget(wario.getPosition());
					damage = goomboss.attacking(wario.getDef());
				}
				break;
			}
		}

		
}

void::Battle::render() {
	beginDraw();
	window->setView(view);
	window->draw(theme);
	window->draw(sonic);



	window->draw(textBox4);

	if (bossMode == false) {
		goombas.render(window);
	}

	else {
		if (goomboss.isAlive()) {
			window->draw(goomboss);
			window->draw(goombossStats);
		}
	}

	if (bullet.isAlive() == true) {
		window->draw(bullet);
	}

	if (hadouken.isAlive() == true) {
		window->draw(hadouken);
	}

	if (textBox6.isAlive()) {
		window->draw(textBox6);
		window->draw(eventString);
	}

	window->draw(megaMan);
	window->draw(wario);
	window->draw(mario);

	if (fireball.isAlive() == true) {
		window->draw(fireball);
	}

	window->draw(textBox1);
	window->draw(textBox2);
	window->draw(textBox3);

	if (textBox5.isAlive()) {
		window->draw(textBox5);
	}

	for (int i = 0; i < 4; i++) {
		window->draw(nameText[i]);
		window->draw(playerStatText[i]);
	}

	if (arrow.isAlive()) {
		window->draw(arrow);
	}

	if (battlePointer.isAlive()) {
		window->draw(battlePointer);
		for (int i = 0; i < 3; i++) {
			window->draw(BattleOptions[i]);
		}
	}

	window->draw(attackString);
	

	for (int i = 0; i < 3; i++) {
		window->draw(itemString[i]);
		window->draw(spAttackOptions[i]);
	}
	
	window->draw(info);
	
	window->draw(fade);
	endDraw();
}

void Battle::setBossMode(bool mode)
{
	bossMode = mode;

}

bool Battle::getBossMode()
{
	return bossMode;
}
