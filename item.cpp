#include "item.h"

Item::Item(string itemname, string itemdescription) {
    name = itemname;
    description = itemdescription; 
}

string Item::getName() {
    return name;
}

string Item::getDescription() {
    return description;
}
