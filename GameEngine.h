#ifndef GAME_ENGINE_H
#define GAME_ENGINE_H

#include <string>
#include <vector>
#include "Character.h" 

using namespace std;

void displayMenuFromFile(Character player, string currentLocation, int currentDay, int maxDays);
MovementResult handleMovement(Character player, string currentLocation, int day);
MovementResult npcInteractions(Character player, string currentLocation, int currentDay);

class GameEngine {
private:
    bool isMultiplayer;
    vector<Character> players;
    vector<string> availableClasses;

    // Internal helper methods to keep code organized
    void displayWelcomeScreen();
    void configureGameMode();
    void selectCharacters();
    void postSelectionMenu();
    void startAdventure();
    void displayAllStats();

public:
    GameEngine();
    void run();
};

#endif