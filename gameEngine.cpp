//Main game logic
#include "gameEngine.h"

Player& GameEngine::getPlayer() {
    return player;
}



bool GameEngine::isGameOver() {
    return false;
}

GameEngine::GameEngine() {
    // Initialize the game engine
    gameOver = false;
}