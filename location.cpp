// Load a location from map file
#include "location.h"


Location::Location(int id) {
    ifstream maps("./data/maps.txt");
    int mapID;
    string filename;
    for(int i = 0; i <= id; i++) {
        getline(maps, mapID);
        getline(maps, filename);
    }
    ifstream mapFile("./data/" + filename + ".txt");
    
    maps.close();
}