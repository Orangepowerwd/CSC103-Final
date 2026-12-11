// Player object
#include "player.h"

Player::Player() {
    health = 100;
    score = 0;
    courage = 100;
    this->name = "Player";
}

string Player::getName() {
    return name;
}

void Player::setName(string name) {
    this->name = name;
}

