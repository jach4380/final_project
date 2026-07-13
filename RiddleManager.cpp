#include "RiddleManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib>

using namespace std;

RiddleManager::RiddleManager() {
    loadRiddles();
}

bool RiddleManager::loadRiddles() {
    ifstream file("riddles.txt");
    if (!file.is_open()) return false;

    string line;
    while (getline(file, line)) {
        if (!line.empty() && line[0] != '#') {
            stringstream ss(line);
            string q, a;
            if (getline(ss, q, '|') && getline(ss, a)) {
                // Clean up trailing and leading spaces
                q.erase(q.find_last_not_of(" \t") + 1);
                a.erase(0, a.find_first_not_of(" \t"));
                
                riddlePool.push_back({q, a});
            }
        }
    }
    return true;
}

bool RiddleManager::askRiddle() {
    if (riddlePool.empty()) {
        cout << "[No riddles loaded! passing challenge]" << endl;
        return true;
    }

    int index = rand() % riddlePool.size();
    cout << "\n[Riddle Encountered!]" << endl;
    cout << "Question: " << riddlePool[index].question << endl;
    cout << "Your Answer: ";
    string input;
    cin >> input;

    if (input == riddlePool[idx].answer) {
        cout << "Correct!" << endl;
        return true;
    }
    cout << "Incorrect!" << endl;
    return false;
}