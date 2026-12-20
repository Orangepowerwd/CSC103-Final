// Load a location from map file
#include "location.h"


Location::Location(int id) {
    ifstream maps("./data/maps.txt");
    string mapID;
    string filename;
    minigameCompleted = false;

    //find the map file name for the given id
    for(int i = 0; i <= id; i++) {
        getline(maps, mapID);
        getline(maps, filename);
    }
    //loads the map file
    ifstream mapFile("./data/" + filename + ".txt");
    getline(mapFile, name);
    getline(mapFile, description);

    //loads required items and their amounts and dialogues
    string requiredItem;
    int requiredItemAmount;
    string requiredItemDialogue;
    mapFile >> requiredItem;
    if(requiredItem != "none") { //Read until ENDREQUIRED, if there is no required item, it will be "none"
        mapFile >> requiredItemAmount;
        mapFile.ignore(); // ignore the newline character after the integer
        getline(mapFile, requiredItemDialogue);
        
        requiredItems.push_back(requiredItem);
        requiredItemAmounts.push_back(requiredItemAmount);
        requiredItemDialogues.push_back(requiredItemDialogue);

        while(mapFile >> requiredItem && requiredItem != "ENDREQUIRED") {
            mapFile >> requiredItemAmount;
            mapFile.ignore(); // ignore the newline character after the integer
            getline(mapFile, requiredItemDialogue);
            requiredItems.push_back(requiredItem);
            requiredItemAmounts.push_back(requiredItemAmount);
            requiredItemDialogues.push_back(requiredItemDialogue);
        }
    }

    mapFile >> nap; //boolean for if the player can nap in this location
    mapFile >> minigame; //minigame id, -1 for none
    mapFile.ignore(); // ignore the newline character after the integer

    //loads enter dialogues
    string dialogue;
    while(getline(mapFile, dialogue) && dialogue != "ENDDIALOGUE") {
        dialogues.push_back(dialogue);
    }

    //loads items and their amounts and dialogues

    int itemAmount;
    bool canPickup;
    bool canUse;
    mapFile >> itemName;
    if(itemName != "none") {
        mapFile >> itemAmount >> canPickup >> canUse;
        mapFile.ignore(); // ignore the newline character after the integer
        getline(mapFile, itemDescription);
        getline(mapFile, state0Text);
        getline(mapFile, state1Text);
        vector<string> itemDialoguesTemp;

        while(getline(mapFile, itemDialogue) && itemDialogue != "ENDITEM") {
            itemDialoguesTemp.push_back({itemDialogue});
        }
        Item newItem(itemName, itemDescription, canPickup, canUse, state0Text, state1Text);
        items.push_back(newItem);
        itemAmounts.push_back(itemAmount);
        itemDialogues.push_back(itemDialoguesTemp);

        while(mapFile >> itemName && itemName != "ENDITEMS") {
            mapFile >> itemAmount >> canPickup >> canUse;
            mapFile.ignore(); // ignore the newline character after the integer
            getline(mapFile, itemDescription);
            getline(mapFile, state0Text);
            getline(mapFile, state1Text);
            vector<string> itemDialoguesTemp;
            while(getline(mapFile, itemDialogue) && itemDialogue != "ENDITEM") {
                itemDialoguesTemp.push_back({itemDialogue});
            }
            Item newItem(itemName, itemDescription, canPickup, canUse, state0Text, state1Text);
            items.push_back(newItem);
            itemAmounts.push_back(itemAmount);
            itemDialogues.push_back(itemDialoguesTemp);
        }
        
    }

    //loads exits and their locations
    string exit;
    int exitLocation;
    while(mapFile >> exit && exit != "ENDDIRECTIONS") {
        mapFile >> exitLocation;
        exits.push_back(exit);
        exitLocations.push_back(exitLocation);
    }

}

string Location::getName() {
    return name;
}

string Location::getDescription() {
    return description;
}

vector<string> Location::getRequiredItems() {
    return requiredItems;
}

vector<string> Location::getRequiredItemDialogues() {
    return requiredItemDialogues;
}

vector<int> Location::getRequiredItemAmounts() {
    return requiredItemAmounts;
}

bool Location::canNap() {
    return nap;
}

int Location::getMinigame() {
    return minigame;
}

vector<string> Location::getDialogues() {
    return dialogues;
}

vector<Item> Location::getItems() {
    return items;
}

vector<int> Location::getItemAmounts() {
    return itemAmounts;
}

vector<vector<string>> Location::getItemDialogues() {
    return itemDialogues;
}

vector<string> Location::getExits() {
    return exits;
}

vector<int> Location::getExitLocations() {
    return exitLocations;
}

void Location::setMinigameCompleted(bool completed) {
    minigameCompleted = completed;
}

bool Location::isMinigameCompleted() {
    return minigameCompleted;
}

void Location::takeItem(int index, int amount) {
    if (index >= 0 && index < (int)itemAmounts.size()) {
        itemAmounts[index] -= amount;
        if (itemAmounts[index] <= 0) {
            items.erase(items.begin() + index);
            itemAmounts.erase(itemAmounts.begin() + index);
            if (index < (int)itemDialogues.size()) {
                itemDialogues.erase(itemDialogues.begin() + index);
            }
        }
    }
}