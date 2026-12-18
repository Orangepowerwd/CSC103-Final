//Main game logic
#include "gameEngine.h"
#include <cstdlib>
#include <ctime>

Player& GameEngine::getPlayer() {
    return player;
}

string GameEngine::getLocationName() {
    return currentLocationName;
}

string GameEngine::getLocationDescription() {
    return locationDescription;
}

bool GameEngine::isGameOver() {
    return gameOver;
}

GameEngine::GameEngine() {
    // Initialize the game engine
    gameOver = false;
    currentLocation = nullptr;
    currentLocationID = -1;
    numZeroCourage = 0;
    srand(time(0));
}

GameEngine::~GameEngine() {
    for (Location* loc : locations) {
        delete loc;
    }
    locations.clear();
}

void GameEngine::delay(int seconds) {
    // Delay for a specified number of seconds
    std::this_thread::sleep_for(std::chrono::seconds(seconds));
}

void GameEngine::delay(double milliseconds) {
    // Delay for a specified number of milliseconds
    std::this_thread::sleep_for(std::chrono::milliseconds((int)milliseconds));
}

vector<string> GameEngine::loadMaps() {
    vector<string> output;
    // Load maps from files or other sources
    fstream maps("./data/maps.txt");
    if (maps.is_open()) {
        int mapID;
        string filename;
        while (maps >> mapID && mapID != -1) {
            maps >> filename;
            Location* location = new Location(mapID);
            locations.push_back(location);
        }
        visitedLocations.resize(locations.size(), false);
        // visitedLocations[0] = true; // testing purpose
        maps.close();
    }
    if (locations.empty()) {
        cout << "Failed to load maps. Exiting the game." << endl;
        exit(1); // Exit the program with an error code
    } else {
        output.push_back("Maps loaded successfully.");
    }
    return output;
}

vector<string> GameEngine::readBeginningStory() {
    vector<string> output;
    fstream story("./data/beginning_story.txt");
    if (story.is_open()) {
        string line;
        while (getline(story, line)) {
            output.push_back(line);
        }
        story.close();
    } else {
        cout << "Failed to open beginning story file." << endl;
        exit(1); // Exit the program with an error code
    }
    return output;
}

void GameEngine::setCurrentLocation(int mapID) {
    if (mapID < 0 || mapID >= locations.size()) {
        cout << "Invalid location ID: " << mapID << endl;
        return;
    }
    currentLocationID = mapID;
    currentLocation = locations[mapID];
    currentLocationName = locations[mapID]->getName();
    if(visitedLocations[mapID] == false) {
        locationDescription = locations[mapID]->getDescription();
        visitedLocations[mapID] = true;
    } else {
        locationDescription = "";
    }
}

vector<string> GameEngine::header() {
    vector<string> output;
    output.push_back(string(50, '-'));
    output.push_back(player.getName());
    output.push_back(currentLocationName);
    output.push_back("Suspicion: " + to_string(player.getSuspicion()));
    output.push_back("Score: " + to_string(player.getScore()));
    output.push_back("Courage: " + to_string(player.getCourage()));
    output.push_back(string(50, '-'));
    return output;
}

vector<string> GameEngine::miniGameText() {
    vector<string> output;
    // Add your mini-game logic here
    if(currentLocation != nullptr && currentLocation->getMinigame() != -1 && !currentLocation->isMinigameCompleted()) {
        output.push_back("Starting mini-game with ID: " + to_string(currentLocation->getMinigame()));
        bool success = false; // Placeholder for mini-game success/failure
        // Implement the mini-game logic based on the ID
        switch(currentLocation->getMinigame()) {
            case 0:
                cout << "Mini-game 0: Guess the number!" << endl;
                // Implement mini-game 0 logic here
                success = true; // Placeholder for success/failure
                break;
            case 1:
                cout << "Mini-game 1: Rock, Paper, Scissors!" << endl;
                // Implement mini-game 1 logic here
                success = true; // Placeholder for success/failure
                break;
                case 2: {
                // Room 18 (Hall of Shifting Doors): 3-Door rand() Mini-Game
                int safeDoor = rand() % 3 + 1;
                string guess;

                cout << "\n--- HALL OF SHIFTING DOORS ---" << endl;
                cout << "Three wooden doors shift in the dark. Only ONE door is safe!" << endl;
                cout << "You have 2 tries to pick the safe door." << endl;

                for (int attempt = 1; attempt <= 2; ++attempt) {
                    cout << "Attempt " << attempt << " of 2 - Pick a door (1, 2, or 3): ";
                    getline(cin, guess);
                    while (guess != "1" && guess != "2" && guess != "3") {
                        if (!guess.empty()) {
                            cout << "Invalid choice. Pick 1, 2, or 3: ";
                        }
                        getline(cin, guess);
                    }

                    if (guess == to_string(safeDoor)) {
                        cout << "Door " << guess << " swings open safely! The path north to the attic is clear." << endl;
                        success = true;
                        break;
                    } else {
                        cout << "Wrong door! The house attacks you in the dark! (-10 Courage)" << endl;
                        player.setCourage(player.getCourage() - 10);
                        if (player.getCourage() < 0) {
                            player.setCourage(0);
                        }
                        if (player.getCourage() == 0) {
                            break;
                        }
                    }
                }

                if (!success) {
                    cout << "The safe door was Door " << safeDoor << ". You barely stumble past it." << endl;
                }
                break;
            }
            default:
                cout << "Unknown mini-game ID." << endl;
                break;
        }
        if(success) {
            output.push_back("Mini-game completed successfully!");
            //EDIT THIS THIS IS JUST A PLACEHOLDER FOR NOW
            player.setScore(player.getScore() + 1); // Increase score if the mini-game is successful
            player.setCourage(player.getCourage() + 1); // Increase courage if the mini-game is successful
            player.setSuspicion(player.getSuspicion() - 1); // Decrease suspicion if the mini-game is successful
        } else {
            output.push_back("Mini-game failed.");
            //EDIT THIS THIS IS JUST A PLACEHOLDER FOR NOW
            //Score stays consistant if the mini-game fails
            player.setCourage(player.getCourage() - 1); // Decrease courage if the mini-game fails
            player.setSuspicion(player.getSuspicion() + 1); // Increase suspicion if the mini-game fails
        }
        currentLocation->setMinigameCompleted(true); // Mark the mini-game as completed
    } 
    return output;
}

vector<string> GameEngine::processCommand(const string& commandIn) {
    vector<string> output;
    //Suspicion check
    if(player.getSuspicion() >= 50) {
        output.push_back("Something creeped up from the back and grabbed you. You are now dead.");
        gameOver = true;
        return output;
    }

    string command = "";
    //Check if the location has chocolate available for pickup
    bool chocolateAvailable = false;
    for(int i = 0; i < currentLocation->getItems().size(); i++) {
        if(currentLocation->getItems()[i].getName() == "chocolate") {
            chocolateAvailable = true;
            break;
        }
    }
    //Convert the command to lowercase for case-insensitive comparison
    for(int i = 0; i < commandIn.length(); i++) {
        command += tolower(commandIn[i]);
    }
    // Process the player's command
    if (command == "exit") {
        gameOver = true;
        output.push_back("Exiting game...");
    }
    //Read current lopcation description
    else if (command == "look" && currentLocation != nullptr) { 
        output.push_back(currentLocation->getDescription());
    }
    //Nap command
    else if (command == "nap" && currentLocation != nullptr) {
        if (currentLocation->canNap()) {
            output.push_back("You take a nap and feel refreshed.");
            player.setCourage(player.getCourage() + 1); // Increase courage after napping
        } else {
            output.push_back("You cannot nap here.");
        }
    }
    //Inventory command
    else if (command == "inventory") {
        output.push_back("Inventory:");
        for (size_t i = 0; i < player.getInventory().size(); ++i) {
            output.push_back(player.getInventory()[i].getName() + " x" + to_string(player.getInventoryAmounts()[i]));
        }
    }
    //Chocolate command
    else if (command == "chocolate" && !chocolateAvailable) {
        bool foundChocolate = false;
        for (size_t i = 0; i < player.getInventory().size(); i++) {
            if (player.getInventory()[i].getName() == "chocolate") {
                foundChocolate = true;
                break;
            }
        }
        if (foundChocolate) {
            string stateText;
            player.useItem("chocolate", stateText); // Use the chocolate item
            if (!stateText.empty()) {
                output.push_back(stateText);
            } else {
                output.push_back("You eat the chocolate and feel a bit better.");
            }
            player.setCourage(player.getCourage() + 10); // Increase courage after eating chocolate
        } else {
            output.push_back("You don't have any chocolate.");
        }
    }
    else {
        bool commandProcessed = false;
        // Check if the command matches any item in the current location
        if(currentLocation != nullptr) {
            vector<Item> items = currentLocation->getItems();
            vector<int> itemAmounts = currentLocation->getItemAmounts();
            vector<vector<string>> itemDialogues = currentLocation->getItemDialogues();
            for (size_t i = 0; i < items.size(); ++i) {
                if (command == items.at(i).getName()) {
                    if (items.at(i).getCanPickup()) {
                        if (itemAmounts.at(i) > 0) {
                            player.addItem(items.at(i), itemAmounts.at(i));
                            currentLocation->takeItem(i, itemAmounts.at(i));
                            for (const string& line : itemDialogues.at(i)) {
                                output.push_back(line);
                            }
                        } else {
                            output.push_back("There is no more " + command + " here.");
                        }
                    } else {
                        for (const string& line : itemDialogues.at(i)) {
                            output.push_back(line);
                        }
                    }
                    commandProcessed = true;
                    break;
                }
            }
        }
        // Check if the command matches any item in the player's inventory
        string stateText;
        if (!commandProcessed && player.useItem(command, stateText)) {
            if (!stateText.empty()) {
                output.push_back(stateText);
            } else {
                output.push_back("You used " + command + ".");
            }
            commandProcessed = true;
        }
        // Check if the command matches any exit in the current location
        if (!commandProcessed && currentLocation != nullptr) {
            vector<string> exits = currentLocation->getExits();
            vector<int> exitLocations = currentLocation->getExitLocations();
            for (size_t i = 0; i < exits.size(); ++i) {
                if (command == exits.at(i)) {
                    int targetID = exitLocations.at(i);
                    bool okToEnter = true;
                    if (targetID >= 0 && targetID < (int)locations.size()) {
                        Location* target = locations[targetID];
                        //Check if the player has the required items to enter the target location
                        for (size_t r = 0; r < target->getRequiredItems().size(); ++r) {
                            string requiredItem = target->getRequiredItems().at(r);
                            int requiredAmount = target->getRequiredItemAmounts().at(r);
                            bool hasRequiredItem = false;
                            for (size_t j = 0; j < player.getInventory().size(); ++j) {
                                if (player.getInventory()[j].getName() == requiredItem && player.getInventoryAmounts()[j] >= requiredAmount) {
                                    hasRequiredItem = true;
                                    break;
                                }
                            }
                            if (!hasRequiredItem) {
                                output.push_back(target->getRequiredItemDialogues().at(r));
                                okToEnter = false;
                                break;
                            }
                        }
                    }
                    if (okToEnter) {
                        if (player.getCourage() > 0) {
                            setCurrentLocation(targetID);
                            player.setCourage(player.getCourage() - 5); // Decrease courage when moving to a new location
                            if (player.getCourage() < 0) {
                                player.setCourage(0);
                            }
                            output.push_back("You move to " + currentLocationName + ".");
                        } else {
                            numZeroCourage += 1;
                            if (numZeroCourage >= 5) {
                                output.push_back("I might as well give up, life is too difficult.");
                                gameOver = true;
                            } else {
                                string targetName = (targetID >= 0 && targetID < (int)locations.size()) ? locations[targetID]->getName() : "there";
                                output.push_back("You are too scared to move to " + targetName + ". You need more courage.");
                            }
                        }
                    } else {
                        output.push_back("There is something that you are missing...");
                    }
                    commandProcessed = true;
                    break;
                }
            }
        }
        if (!commandProcessed) {
            output.push_back("Unknown command: " + command); 
        }
    }
    return output;
}
