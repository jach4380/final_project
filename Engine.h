#ifndef ENGINE_H
#define ENGINE_H

#include <vector>
#include "Character.h"
#include "Location.h"

class GameEngine {
private:
    std::vector<Character> party;
    Location worldMap[5];
    bool isMultiplayer;

public:
    GameEngine();
    void createParty();
    void loadWorldData(); // File I/O
    void runGameLoop();
};

#endif