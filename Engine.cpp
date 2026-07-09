#include "Engine.h"
#include <iostream>
#include <fstream> // Requirement Check: File I/O

using namespace std; 

GameEngine::GameEngine() : isMultiplayer(false) {}

void GameEngine::loadWorldData() {
    // Generate a temporary file simulating stored world/monster configuration data
    ofstream outData("world_config.txt");
    outData << "Oakhaven_Village Clean\n";
    outData << "Magic_Academy School\n";
    outData << "Shadow_Forest Monster\n";
    outData << "Capital_Market Shop\n";
    outData << "Demon_Castle Monster\n";
    outData.close();

    // Read it back in using stream operations
    ifstream inData("world_config.txt");
    string line;
    int index = 0;
    while (getline(inData, line) && index < 5) {
        worldMap[index] = Location(line);
        index++;
    }
    inData.close();
}

void GameEngine::createParty() {
    string userName;
    int choice;
    int membersCount = 1;

    cout << "Would you like to play Multiplayer Co-Op? (1 = Yes, 0 = No): ";
    int mpChoice;
    cin >> mpChoice;
    if(mpChoice == 1) {
        cout << "How many friends are joining you? (2-3 players total): ";
        cin >> membersCount;
    }

    for (int i = 0; i < membersCount; i++) {
        cout << "\nEnter name for Player " << (i + 1) << ": ";
        cin >> userName;

        cout << "Choose class:\n1. Warrior\n2. Mage\n3. Cleric\n4. Rogue\nChoice: ";
        cin >> choice;

        if (choice == 1) party.push_back(Warrior(userName));
        else if (choice == 2) party.push_back(Mage(userName));
        else if (choice == 3) party.push_back(Cleric(userName));
        else party.push_back(Rogue(userName));
    }
}

void GameEngine::runGameLoop() {
    bool running = true;
    while (running) {
        cout << "\n======= MAIN MENU =======" << endl;
        cout << "1. Display Party Stats" << endl;
        cout << "2. Travel to a Location & Quest" << endl;
        cout << "3. Lodge at an Inn (Rest Party - 10 Gold per player)" << endl;
        cout << "4. Quit Game" << endl;
        cout << "Choice: ";
        
        int menuChoice;
        cin >> menuChoice;

        if (menuChoice == 1) {
            for (int i = 0; i < party.size(); i++) {
                party[i].showStats();
            }
        } 
        else if (menuChoice == 2) {
            cout << "\nChoose Destination:" << endl;
            for (int i = 0; i < 5; i++) {
                cout << i << ". " << worldMap[i].getName() << endl;
            }
            cout << "Choice (0-4): ";
            int locChoice;
            cin >> locChoice;

            if (locChoice >= 0 && locChoice < 5) {
                for (int i = 0; i < party.size(); i++) {
                    cout << "\n>> " << party[i].getName() << "'s Action phase:";
                    worldMap[locChoice].executeQuest(party[i]);
                }
            }
        } 
        else if (menuChoice == 3) {
            for (int i = 0; i < party.size(); i++) {
                if (party[i].getGold() >= 10) {
                    party[i].rest();
                    party[i].addGold(-10);
                } else {
                    cout << party[i].getName() << " didn't have enough gold to lodge!" << endl;
                }
            }
        } 
        else {
            running = false;
        }

        // Win conditions evaluation
        int totalScrolls = 0;
        for(int i = 0; i < party.size(); i++) {
        totalScrolls += party[i].getScrolls();
        
        if (totalScrolls >= 7) {
            cout << "\n🎉 VICTORY! Your party gathered 7 Grimoires and banished the Demon King forever!" << endl;
            running = false;
            }
        }
    }
}