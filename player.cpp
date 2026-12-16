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

int Player::getSuspicion() {
    return suspicion;
}

void Player::setSuspicion(int amount) {
    suspicion = amount;
}

int Player::getScore() {
    return score;
}

void Player::setScore(int amount) {
    score = amount;
}

int Player::getCourage() {
    return courage;
}

void Player::setCourage(int amount) {
    courage = amount;
}

void Player::addItem(Item item, int amount) {
    // Check if the item already exists in the inventory
    for (size_t i = 0; i < inventory.size(); ++i) {
        if (inventory[i].getName() == item.getName()) {
            inventoryAmounts[i] += amount;
            return;
        }
    }
    // If the item does not exist, add it to the inventory
    inventory.push_back(item);
    inventoryAmounts.push_back(amount);

    //Check and remove any items with 0 or less amount
    for(int i = 0; i < inventoryAmounts.size(); i++) {
        if(inventoryAmounts[i] <= 0) {
            inventory.erase(inventory.begin() + i);
            inventoryAmounts.erase(inventoryAmounts.begin() + i);
        }
    }
}



