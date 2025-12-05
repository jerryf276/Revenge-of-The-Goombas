// Game State Class
// Simple game state controller. enum lists possible game states (can be modified), tracks and updates the current state
// @author Paul Robertson

#pragma once

// Possible states. This enum can be modified to add additional states as required.
enum class State { TITLE, OVERWORLD, BATTLE, PAUSE, END, GAME_OVER, TUTORIAL, OPTIONS, DECIDER};

//The decider state is used for when you exit the tutorial and options game state, to decide whether the last game state was
//the pause menu or title screen.

class GameState
{
public:
	// Set the current state
	void setCurrentState(State s);
	// Returns the current state.
	State getCurrentState();

protected:
	State currentState;
};