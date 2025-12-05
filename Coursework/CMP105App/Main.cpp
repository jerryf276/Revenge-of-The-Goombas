// Main
// Entry point of the application.
// Handles window creation and window events.
// Contains the game loop, updates input class and contains the level objects.
// @author Paul Robertson

#include <iostream>
#include "Level.h"
#include "Battle.h"
#include "PauseMenu.h"
#include "OptionsMenu.h"
#include "TitleScreen.h"
#include "GameOver.h"
#include "HowToPlay.h"
#include "GameFinished.h"
#include "Framework/AudioManager.h"
#include "Framework/GameState.h"

void windowProcess(sf::RenderWindow* window, Input* in)
{
	// Handle window events.
	sf::Event event;
	while (window->pollEvent(event))
	{
		switch (event.type)
		{
		case sf::Event::Closed:
			window->close();
			break;
		case sf::Event::Resized:
			window->setView(sf::View(sf::FloatRect(0.f, 0.f, (float)event.size.width, (float)event.size.height)));
			break;
		case sf::Event::KeyPressed:
			// update input class
			in->setKeyDown(event.key.code);
			break;
		case sf::Event::KeyReleased:
			//update input class
			in->setKeyUp(event.key.code);
			break;
		case sf::Event::MouseMoved:
			//update input class
			in->setMousePosition(event.mouseMove.x, event.mouseMove.y);
			break;
		case sf::Event::MouseButtonPressed:
			if (event.mouseButton.button == sf::Mouse::Left)
			{
				//update input class
				in->setLeftMouse(Input::MouseState::PRESSED);
			}
			else if (event.mouseButton.button == sf::Mouse::Right)
			{
				in->setRightMouse(Input::MouseState::PRESSED);
			}
			break;
		case sf::Event::MouseButtonReleased:
			if (event.mouseButton.button == sf::Mouse::Left)
			{
				//update input class
				in->setLeftMouse(Input::MouseState::UP);
			}
			else if (event.mouseButton.button == sf::Mouse::Right)
			{
				in->setRightMouse(Input::MouseState::UP);
			}
			break;
		default:
			// don't handle other events
			break;
		}
	}
}

int main()
{
	//Create the window
	sf::RenderWindow window(sf::VideoMode(1200, 675), "Revenge of the Goombas");
	// Initialise input and level objects.

	//Input objects
	Input input;
	AudioManager audioManager;
	GameState gameState;
	GameState lastState;
	//Level objects
	Level level(&window, &input, &gameState, &audioManager);
	Battle battle(&window, &input, &gameState, &audioManager);
	PauseMenu pauseMenu(&window, &input, &gameState, &audioManager);
	TitleScreen titleScreen(&window, &input, &gameState, &audioManager);
	OptionsMenu optionsMenu(&window, &input, &gameState, &audioManager);
	HowToPlay howToPlay(&window, &input, &gameState, &audioManager);
	GameOver gameOver(&window, &input, &gameState, &audioManager);
	GameFinished ended(&window, &input, &gameState, &audioManager);

	// Initialise objects for delta time
	sf::Clock clock;
	float deltaTime;
	//Starting game state
	gameState.setCurrentState(State::TITLE);

	// Game Loop
	//Process window events

	while (window.isOpen())
	{
			windowProcess(&window, &input);

			// Calculate delta time. How much time has passed 
			// since it was last calculated (in seconds) and restart the clock.
			deltaTime = clock.restart().asSeconds();

			if (deltaTime <= 0.0167) {
				//This is to stop the physics and anything using deltaTime from breaking when you drag the window or resize it.
				//This is because when you drag the window or resize it, delta time would continue

				// Call standard game loop functions (input, update and render)
				switch (gameState.getCurrentState()) {
				case State::OVERWORLD:
					if (gameOver.isGameOver() == true || ended.isGameOver() == true) {
						//If the player selects "restart" on the game over or finish screen, these five game states will need to be reset.
						//This is where the object gets destroyed and recreated, and the stack memory is recycled. In other words, calling the destructor and then making a new object in place of that memory location.
						//I found out how to do this through this link - https://stackoverflow.com/questions/1124634/call-destructor-and-then-constructor-resetting-an-object
						(&level)->~Level();
						new (&level) Level(&window, &input, &gameState, &audioManager);

						(&battle)->~Battle();
						new (&battle) Battle(&window, &input, &gameState, &audioManager);

						(&pauseMenu)->~PauseMenu();
						new (&pauseMenu) PauseMenu(&window, &input, &gameState, &audioManager);

						(&gameOver)->~GameOver();
						new (&gameOver) GameOver(&window, &input, &gameState, &audioManager);

						(&ended)->~GameFinished();
						new (&ended) GameFinished(&window, &input, &gameState, &audioManager);
					}
					level.handleInput(deltaTime);
					level.update(deltaTime);
					level.render();
					break;

				case State::BATTLE:
					if (battle.getBossMode() != level.isBossActivated()) {
						battle.setBossMode(level.isBossActivated());
					}
					battle.handleInput(deltaTime);
					battle.update(deltaTime);
					battle.render();
					break;

				case State::PAUSE:
					lastState.setCurrentState(State::PAUSE);
					pauseMenu.handleInput(deltaTime);
					pauseMenu.update(deltaTime);
					pauseMenu.render();
					break;

				case State::TITLE:
					//If the player selects "title screen" and then "yes" on the game over, finish screen or pause screen, these five game states will need to be reset.
					//This is where the object gets destroyed and recreated, and the stack memory is recycled. In other words, calling the destructor and then making a new object in place of that memory location.
					//I found out how to do this through this link - https://stackoverflow.com/questions/1124634/call-destructor-and-then-constructor-resetting-an-object
					if (pauseMenu.isGameOver() == true || gameOver.isGameOver() == true || ended.isGameOver() == true) {
						(&level)->~Level();
						new (&level) Level(&window, &input, &gameState, &audioManager);

						(&battle)->~Battle();
						new (&battle) Battle(&window, &input, &gameState, &audioManager);

						(&pauseMenu)->~PauseMenu();
						new (&pauseMenu) PauseMenu(&window, &input, &gameState, &audioManager);

						(&gameOver)->~GameOver();
						new (&gameOver) GameOver(&window, &input, &gameState, &audioManager);

						(&ended)->~GameFinished();
						new (&ended) GameFinished(&window, &input, &gameState, &audioManager);
					}
					lastState.setCurrentState(State::TITLE);
					titleScreen.handleInput(deltaTime);
					titleScreen.update(deltaTime);
					titleScreen.render();
					break;

				case State::TUTORIAL:
					howToPlay.handleInput(deltaTime);
					howToPlay.update(deltaTime);
					howToPlay.render();
					break;

				case State::OPTIONS:
					optionsMenu.handleInput(deltaTime);
					optionsMenu.update(deltaTime);
					optionsMenu.render();
					break;
				case State::DECIDER:
					if (lastState.getCurrentState() == State::TITLE) {
						//After exiting the tutorial or options screen, the game will need to know whether or not the previous screen was the title screen or the pause screen
						gameState.setCurrentState(State::TITLE);
					}
					else {
						gameState.setCurrentState(State::PAUSE);
					}
					break;
				case State::GAME_OVER:
					gameOver.handleInput(deltaTime);
					gameOver.update(deltaTime);
					gameOver.render();
					break;
				case State::END:
					ended.handleInput(deltaTime);
					ended.update(deltaTime);
					ended.render();
					break;
				}
				input.update();
			}
	}
}
