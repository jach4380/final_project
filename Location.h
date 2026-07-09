#ifndef LOCATION_H
#define LOCATION_H

#include <string>
#include "Character.h"

using namespace std; 

class Location {
private:
    string name;
    string activityType; // "Monster", "School", "Clean", "Shop"

public:
    Location();
    Location(string dataLine); //parses raw data

    string getName();
    Character executeQuest(Character player);
};

#endif