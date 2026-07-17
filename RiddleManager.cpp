#include "RiddleManager.h"
#include "Character.h"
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
    file.close(); 
    return true;
}

RiddleResult RiddleManager::askRiddle(Character player) {
    RiddleResult result{false, player}; 
    // result.playerState = player; 
    // result.isCorrect = false; 
    if (riddlePool.empty()) {
        cout << "[No riddles loaded! passing challenge]" << endl;
        return result;
    }

    int index = rand() % riddlePool.size();
    cout << "\n[Riddle Encountered!]" << endl;
    cout << "Question: " << riddlePool[index].question << endl;
    
    if(result.playerState.getHints() > 0){
        cout << "Would you like to use a hint? (" << result.playerState.getHints() << "remaining) [y / n]: ";
        char choice; 
        cin >> choice; 
        if(choice == 'y' || choice == 'Y'){
            result.playerState.useHint(); //Updates the state inside our result struct
            string ans = riddlePool[index].answer; 
            cout << "[HINT]: The answer starts with " << ans[0] << " and is " << ans.length() << " letters long." << endl;
        }
    }

    cout << "Your Answer: ";
    string input;
    cin >> input;

    if (input == riddlePool[index].answer) {
        cout << "Correct!" << endl;
        result.isCorrect = true;
    }else{
    cout << "Incorrect! (Answer was:" << riddlePool[index].answer << ")" << endl;
    }
    return result;
}