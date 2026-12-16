#ifndef ITEM_H
#define ITEM_H

#include <iostream>
#include <string>
using namespace std;

class Item {
public:
    Item(string name, string description);
    string getName();
    string getDescription();
private:
    string name;
    string description;
};

#endif