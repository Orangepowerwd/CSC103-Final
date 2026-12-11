// Player object
#include "player.h"

Player::Player() {
    suspicion = 0;
    score = 0;
    courage = 25;
    this->name = "Player";
}

string Player::getName() {
    return name;
}

void Player::setName(string name) {
    this->name = name;
}

