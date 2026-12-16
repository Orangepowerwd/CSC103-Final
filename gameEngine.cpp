//Main game logic
#include "gameEngine.h"

Player& GameEngine::getPlayer() {
    return player;
}

string GameEngine::getLocationName() {
    return currentLocation;
}

string GameEngine::getLocationDescription() {
    return locationDescription;
}

bool GameEngine::isGameOver() {
    return false;
}

GameEngine::GameEngine() {
    // Initialize the game engine
    gameOver = false;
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
    currentLocation = locations[mapID]->getName();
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
    output.push_back(currentLocation);
    output.push_back("Suspicion: " + to_string(player.getSuspicion()));
    output.push_back("Score: " + to_string(player.getScore()));
    output.push_back("Courage: " + to_string(player.getCourage()));
    output.push_back(string(50, '-'));
    return output;
}

