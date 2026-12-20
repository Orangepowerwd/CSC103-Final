#include "item.h"

Item::Item(string itemname, string itemdescription, bool pickup, bool use, string s0Text, string s1Text) {
    //Initialize the item with the provided parameters from reading files
    name = itemname;
    description = itemdescription;
    canPickup = pickup;
    canUse = use;
    isUsing = false;
    state0Text = s0Text;
    state1Text = s1Text;
}

string Item::getName() {
    return name;
}

string Item::getDescription() {
    return description;
}

bool Item::getCanPickup() {
    return canPickup;
}

bool Item::getCanUse() {
    return canUse;
}

bool Item::getIsUsing() {
    return isUsing;
}

string Item::getState0Text() {
    return state0Text;
}

string Item::getState1Text() {
    return state1Text;
}

string Item::getStateText() {
    return isUsing ? state1Text : state0Text;
}

void Item::changeState() {
    isUsing = !isUsing;
}
