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
    if (amount < 0) {
        courage = 0;
    } else if (amount > 100) {
        courage = 100;
    } else {
        courage = amount;
    }
}

vector<Item> Player::getInventory() {
    return inventory;
}

vector<int> Player::getInventoryAmounts() {
    return inventoryAmounts;
}

void Player::addItem(Item item, int amount) {
    // Check if the item already exists in the inventory
    bool found = false;
    for (size_t i = 0; i < inventory.size(); ++i) {
        if (inventory[i].getName() == item.getName()) {
            inventoryAmounts[i] += amount;
            found = true;
            break;
        }
    }
    // If the item does not exist, add it to the inventory
    if (!found && amount > 0) {
        inventory.push_back(item);
        inventoryAmounts.push_back(amount);
    }

    // Check and remove any items with 0 or less amount
    for (int i = 0; i < (int)inventoryAmounts.size(); i++) {
        if (inventoryAmounts[i] <= 0) {
            inventory.erase(inventory.begin() + i);
            inventoryAmounts.erase(inventoryAmounts.begin() + i);
            i--;
        }
    }
}

// Use an item from the inventory
bool Player::useItem(const string& itemName, string& stateText) {
    for (size_t i = 0; i < inventory.size(); ++i) {
        if (inventory[i].getName() == itemName) {
            inventory[i].changeState(); 
            stateText = inventory[i].getStateText();
            //Check if the item is one time use
            if (inventory[i].getCanUse()) {
                inventoryAmounts[i] -= 1;
                //Remove if no more of the item left
                if (inventoryAmounts[i] <= 0) {
                    inventory.erase(inventory.begin() + i);
                    inventoryAmounts.erase(inventoryAmounts.begin() + i);
                }
            }
            return true;
        }
    }
    return false;
}



