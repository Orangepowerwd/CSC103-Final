//Main game logic
#include "gameEngine.h"

Player& GameEngine::getPlayer() {
    return player;
}

bool gameOver() {
    return gameOver;
}
    
GameEngine::GameEngine() {
    // Initialize the game engine
    gameOver = false;
}