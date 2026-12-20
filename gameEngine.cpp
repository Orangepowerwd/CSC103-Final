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

vector<string> GameEngine::getLocationDialogues() {
    return locationDialogues;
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
    numNap = 0;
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
    // Load maps from files
    fstream maps("./data/maps.txt");
    if (maps.is_open()) {
        int mapID;
        string filename;
        while (maps >> mapID && mapID != -1) { //Load until -1
            maps >> filename;
            Location* location = new Location(mapID); //heap location 
            locations.push_back(location); //add to loaded locations vector
        }
        visitedLocations.resize(locations.size(), false); //Initialize as false
        // visitedLocations[0] = true; // testing purpose
        maps.close();
    }
    if (locations.empty()) {
        cout << "Failed to load maps. Exiting the game." << endl; //Shouldn't happen, check files
        exit(1); // Exit the program with an error code
    } else {
        output.push_back("Maps loaded successfully.");
    }
    return output;
}

//Loads the ASCII art for items from files
vector<string> GameEngine::loadItemAscii() {
    vector<string> output;
    fstream itemsFile("./data/items.txt");
    if (itemsFile.is_open()) {
        int itemID;
        string itemName;
        while (itemsFile >> itemID && itemID != -1) { //load until -1
            if (itemsFile >> itemName) {
                ifstream artFile("./data/" + itemName + ".txt");
                vector<string> artLines;
                if (artFile.is_open()) {
                    string line;
                    while (getline(artFile, line) && line != "ENDASCII") { //load until ENDASCII for the full art
                        artLines.push_back(line); //pushes strings to a vector for an art
                    }
                    artFile.close();
                }
                itemAsciiNames.push_back(itemName); //Name for the arts
                itemAsciiArts.push_back(artLines); //Vector of vectors of strings for the arts themselves
            }
        }
        itemsFile.close();
    }
    if (itemAsciiNames.empty()) {
        output.push_back("No item ASCII art loaded."); //Shouldn't happen, check files
    } else {
        output.push_back("Item ASCII art loaded successfully.");
    }
    return output;
}

vector<string> GameEngine::getItemAscii(const string& itemName) { //Read the ASCII art for a specific item by name
    for (int i = 0; i < (int)itemAsciiNames.size(); i++) {
        if (itemAsciiNames[i] == itemName) {
            return itemAsciiArts[i];
        }
    }
    return {};
}

vector<string> GameEngine::readBeginningStory() { //Read once at the beginning of the game
    vector<string> output;
    fstream story("./data/beginning_story.txt");
    if (story.is_open()) {
        string line;
        while (getline(story, line)) {
            output.push_back(line);
        }
        story.close();
    } else {
        cout << "Failed to open beginning story file." << endl; //Shouldn't happen, check files
        exit(1); // Exit the program with an error code
    }
    return output;
}

//Sets the current location based on the map ID and updates the location description and dialogues accordingly
void GameEngine::setCurrentLocation(int mapID) {
    if (mapID < 0 || mapID >= locations.size()) { //Verify mapID
        cout << "Invalid location ID: " << mapID << endl;
        return;
    }
    //Use map ID to find and load the map Location object to currentLocation 
    currentLocationID = mapID;
    currentLocation = locations[mapID]; 
    currentLocationName = locations[mapID]->getName();
    if(visitedLocations[mapID] == false) {
        locationDescription = locations[mapID]->getDescription();
        locationDialogues = locations[mapID]->getDialogues();
        visitedLocations[mapID] = true;
    } else {
        locationDescription = "";
        locationDialogues.clear();
    }
}

//After every command show header of player info and location info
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

//Minigame, made for Text UI, textbased game
vector<string> GameEngine::miniGameText() {
    vector<string> output;
    if(currentLocation != nullptr && currentLocation->getMinigame() != -1 && !currentLocation->isMinigameCompleted()) {
        output.push_back("Starting mini-game with ID: " + to_string(currentLocation->getMinigame()));
        bool success = false; // Placeholder for mini-game success/failure
        // Implement the mini-game logic based on the ID
        switch(currentLocation->getMinigame()) {
            case 1: {
                // Room 9 (Willie's Porch): Black Cat Sphinx Riddle
                //Riddle by Gemini augmented search engine
                cout << "\n--- WILLIE'S PORCH ---" << endl;
                cout << "A sleek black cat sits dead center on the welcome mat, its yellow eyes locked onto yours." << endl;
                cout << "Suddenly, the cat asks you a riddle:" << endl;
                cout << "\"I follow you closely when the light is bright, but I abandon you completely in the blackest night. I have no voice, yet I mimic your every move.\"" << endl;
                cout << "Your answer: ";
                string answer;
                getline(cin, answer);
                while (answer.empty()) {
                    getline(cin, answer); //You cannot get away but saying nothing 
                }
                string lowerAnswer; //Handle user entering weird cases
                for (char c : answer) {
                    if (!isspace(static_cast<unsigned char>(c))) {
                        lowerAnswer += tolower(static_cast<unsigned char>(c));
                    }
                }
                //Thanks and give credit to Gemini for creating the double hash
                string correctAnswer = "1cbe43fb79dbee58"; //Yep I don't show answer in code
                lowerAnswer = doubleHashString(lowerAnswer);
                if (lowerAnswer == correctAnswer) {
                    string catResult = "You solved the riddle ";
                    if (rand() % 5 == 0) { //Answering correctly does not mean you win the game immediately, but you have a chance
                        output.push_back("The black cat nods slowly. The front door swings open, and Dill suddenly walks right out of the house!");
                        catResult += "and brought Dill home safely!";
                        output.push_back(catResult);
                        success = true;
                        gameOver = true;
                    }
                    else {
                        output.push_back("The black cat nods slowly and fades into the shadows.");
                        catResult += "but nothing happened!";
                        output.push_back(catResult);
                        success = true;
                    }
                } else {
                    output.push_back("Wrong! The black cat hisses and disappears right in front of your eyes in an instant.");
                    success = false;
                }
                break;
            }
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
                    while (guess != "1" && guess != "2" && guess != "3") { //Refuse when user enters invalid input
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
            player.setScore(player.getScore() + 50); // Increase score if the mini-game is successful
            player.setCourage(player.getCourage() + 5); // Increase courage if the mini-game is successful
            player.setSuspicion(player.getSuspicion() - 5); // Decrease suspicion if the mini-game is successful
        } else {
            output.push_back("Mini-game failed.");
            //Score stays consistant if the mini-game fails
            player.setCourage(player.getCourage() - 5); // Decrease courage if the mini-game fails
            player.setSuspicion(player.getSuspicion() + 5); // Increase suspicion if the mini-game fails
        }
        currentLocation->setMinigameCompleted(true); // Mark the mini-game as completed
    } 
    return output;
}

vector<string> GameEngine::processCommand(const string& commandIn) {
    vector<string> output;
    //Suspicion check
    if(player.getSuspicion() >= 20) {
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
    //Help command
    else if (command == "help") {
        output.push_back("--- Available Commands ---");
        output.push_back("north / south / east / west : Move to an adjacent room");
        output.push_back("look                        : View the current room description");
        output.push_back("inventory                   : View items in your bag");
        output.push_back("nap                         : Rest to regain courage (safe rooms only)");
        output.push_back("chocolate                   : Eat chocolate (adds courage)");
        output.push_back("here                        : View items in the current room");
        output.push_back("<item name>                 : Pick up an item or use one from your bag");
        output.push_back("help                        : Show this command list");
        output.push_back("exit                        : Quit the game");
    }
    //Read current location description
    else if (command == "look" && currentLocation != nullptr) { 
        output.push_back(currentLocation->getDescription());
    }
    //Nap command
    else if (command == "nap" && currentLocation != nullptr) {
        numNap ++;
        if (currentLocation->canNap()) {
            if(numNap >= 5) { //Don't sleep too much, lazy player does not get rewarded
                numNap = 5;
                player.setSuspicion(player.getSuspicion() + 5);
                player.setCourage(player.getCourage() - 5);
                output.push_back("Hey you can't stop here and sleep all day! Let's get moving!");
            }
            else {
                output.push_back("You take a nap and feel refreshed."); //Small naps are good for courage
                player.setCourage(player.getCourage() + 5); // Increase courage after napping
            }
        } 
        else {
            output.push_back("You cannot nap here."); //As said you can't sleep here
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
                foundChocolate = true; //OMG you have chocolate 
                break;
            }
        }
        if (foundChocolate) {
            vector<string> art = getItemAscii("chocolate");
            for (const string& line : art) {
                output.push_back(line);
            }
            string stateText;
            player.useItem("chocolate", stateText); // Use the chocolate item
            if (!stateText.empty()) {
                output.push_back(stateText);
            } else {
                output.push_back("You eat the chocolate and feel a bit better."); //Sweet
            }
            player.setCourage(player.getCourage() + 15); // Increase courage after eating chocolate
        } else {
            output.push_back("You don't have any chocolate."); //:(
        }
    }
    else if (command == "dill" && currentLocation->getName() == "The Boarded Attic") { //The end?
        output.push_back("Dill is here, wagging his tail happily. He seems to be waiting for you.");
        gameOver = true; // End the game when the player finds Dill
    }
    else if (command == "here") {
        for(int i = 0; i < currentLocation->getItems().size(); i++) {
            output.push_back(currentLocation->getItems()[i].getName() + " x" + to_string(currentLocation->getItemAmounts()[i]));
        }
    }
    else {
        bool commandProcessed = false;
        // Check if the command matches any item in the current location
        if(currentLocation != nullptr) {
            // Get the items, amounts, and dialogues from the current location
            vector<Item> items = currentLocation->getItems();
            vector<int> itemAmounts = currentLocation->getItemAmounts();
            vector<vector<string>> itemDialogues = currentLocation->getItemDialogues();
            for (size_t i = 0; i < items.size(); ++i) {
                if (command == items.at(i).getName()) {
                    if (items.at(i).getCanPickup()) { //Check if the item can go in inventory
                        if (itemAmounts.at(i) > 0) { //You dont't add air to your inventory
                            player.addItem(items.at(i), itemAmounts.at(i));
                            currentLocation->takeItem(i, itemAmounts.at(i));
                            vector<string> art = getItemAscii(command); //Show art when dealing with items
                            for (const string& line : art) {
                                output.push_back(line);
                            }
                            for (const string& line : itemDialogues.at(i)) {
                                output.push_back(line);
                            }
                        } else {
                            output.push_back("There is no more " + command + " here."); //:(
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
            vector<string> art = getItemAscii(command); //Show art when dealing with items
            for (const string& line : art) {
                output.push_back(line);
            }
            if (!stateText.empty()) {
                output.push_back(stateText);
            } else {
                output.push_back("You used " + command + ".");
            }
            commandProcessed = true;
        }
        // Check if the command matches any exit in the current location
        if (!commandProcessed && currentLocation != nullptr) {
            vector<string> exits = currentLocation->getExits(); //Get the exit name
            vector<int> exitLocations = currentLocation->getExitLocations(); //Get the exit location ID       
            for (size_t i = 0; i < exits.size(); ++i) {
                if (command == exits.at(i)) {
                    int targetID = exitLocations.at(i);
                    bool okToEnter = true;
                    if (targetID >= 0 && targetID < (int)locations.size()) {
                        Location* target = locations[targetID];
                        //Check if the player has the required items to enter the target location
                        for (size_t r = 0; r < target->getRequiredItems().size(); ++r) { //Check item needed before going
                            string requiredItem = target->getRequiredItems().at(r);
                            int requiredAmount = target->getRequiredItemAmounts().at(r);
                            bool hasRequiredItem = false;
                            for (size_t j = 0; j < player.getInventory().size(); ++j) {
                                if (player.getInventory()[j].getName() == requiredItem && player.getInventoryAmounts()[j] >= requiredAmount) {
                                    hasRequiredItem = true;
                                    break;
                                }
                            }
                            if (!hasRequiredItem) { //Check around for more items
                                output.push_back(target->getRequiredItemDialogues().at(r));
                                okToEnter = false;
                                break;
                            }
                        }
                    }
                    if (okToEnter) { //Item check passed, now check courage
                        if (player.getCourage() > 0) {
                            setCurrentLocation(targetID);
                            player.setCourage(player.getCourage() - 5); // Decrease courage when moving to a new location
                            if (player.getCourage() < 0) {
                                player.setCourage(0);
                            }
                            numNap = 0; // Reset nap count when moving to a new location
                            output.push_back("You move to " + currentLocationName + ".");
                            for (const string& line : locationDialogues) {
                                output.push_back(line);
                            }
                        } else {
                            numZeroCourage += 1; 
                            if (numZeroCourage >= 5) { //Kg the player insist to go on with 0 courage, they will quit
                                output.push_back("I might as well give up, life is too difficult.");
                                gameOver = true;
                            } else {
                                string targetName = (targetID >= 0 && targetID < (int)locations.size()) ? locations[targetID]->getName() : "there";
                                output.push_back("You are too scared to move to " + targetName + ". You need more courage."); //Low courage, nap to fix
                            }
                        }
                    } else {
                        output.push_back("There is something that you are missing..."); //You are missing a required item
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
