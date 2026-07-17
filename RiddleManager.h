#ifndef RIDDLE_MANAGER_H
#define RIDDLE_MANAGER_H

#include <string>
#include <vector>
#include "Character.h"

using namespace std; 

struct Riddle {
    string question;
    string answer;
};
struct RiddleResult{
    bool isCorrect; 
    Character playerState; 
};

class RiddleManager {
private:
    vector<Riddle> riddlePool;
    bool loadRiddles();

public:
    RiddleManager();
    bool askRiddle();
    RiddleResult askRiddle(Character player);
};

#endif