#include "Location.h"
#include <iostream>
#include <sstream> // Requirement Check: stringstreams

using namespace std;

Location::Location() : name("Unknown"), activityType("None") {}

Location::Location(std::string dataLine) {
    // Uses stringstream to parse space-separated setup information
    stringstream ss(dataLine);
    ss >> name >> activityType;
}

string Location::getName() { 
    return name; 
    }

Character Location::executeQuest(Character player) { // Fixed: Changed void to Character
    cout << "\n--- Questing at " << name << " ---" << endl;

    if (activityType == "Monster") {
        cout << "You fought a vicious monster! Lost 20 HP, earned 40 Gold!" << endl;
        player.modifyHP(-20); // Saves the returned character state
        player.modifyGold(40);
    } 
    else if (activityType == "School") {
        cout << "You attended classes. Your intellect shines! Found 1 Scroll." << endl;
        player.addScroll();
    } 
    else if (activityType == "Clean") {
        cout << "You did mundane cleaning chores safely. Earned 15 Gold!" << endl;     
        player.modifyGold(15);
    } 
    else if (activityType == "Shop") {
        cout << "Checking the shelves... You bought food and found a hidden Grimoire scroll!" << endl;
        player.addScroll();
        player.modifyGold(-10);
    }

    return player; 
}