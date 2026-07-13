#ifndef RIDDLE_MANAGER_H
#define RIDDLE_MANAGER_H

#include <string>
#include <vector>

using namespace std; 

struct Riddle {
    string question;
    string answer;
};

class RiddleManager {
private:
    vector<Riddle> riddlePool;
    bool loadRiddles();

public:
    RiddleManager();
    bool askRiddle();
};

#endif