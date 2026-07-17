#include "GameEngine.h"
#include <iostream>

using namespace std;

GameEngine::GameEngine() {
    isMultiplayer = false;
    availableClasses = {"Warrior", "Mage", "Priest", "Rogue"};
}

void GameEngine::displayWelcomeScreen() {
    cout << "========================================================================\n";
    cout << "                    WELCOME TO THE FINAL BUNDLE                         \n";
    cout << "========================================================================\n";
    cout << "          Prepare yourself for an epic journey through Ländereien...   \n\n";
}

void GameEngine::configureGameMode() {
    int choice = 0;
    while (choice != 1 && choice != 2) {
        cout << "Select Game Mode:\n";
        cout << "1. Solo (Single Player)\n";
        cout << "2. Multiplayer (2 Players)\n";
        cout << "Choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n'); 
            continue;
        }
        if (choice != 1 && choice != 2) {
            cout << "[!] Invalid mode. Please enter 1 or 2.\n\n";
        }
    }
    isMultiplayer = (choice == 2);
    cin.ignore(10000, '\n'); // Clean the newline immediately after choosing mode!
}

void GameEngine::selectCharacters() {
    int totalPlayers = isMultiplayer ? 2 : 1;
    vector<bool> classClaimed(availableClasses.size(), false);

    for (int i = 1; i <= totalPlayers; ++i) {
        string userName;
        cout << "\n------------------------------------------------------------------------\n";
        if (isMultiplayer) {
            cout << "PLAYER " << i << ": Enter your character's name: ";
        } else {
            cout << "Enter your character's name: ";
        }
        
        // REMOVED cin.ignore from here so it doesn't discard player name inputs!
        getline(cin, userName);

        bool validSelection = false;
        while (!validSelection) {
            cout << "\nAvailable character classes:\n";
            for (size_t idx = 0; idx < availableClasses.size(); ++idx) {
                cout << idx + 1 << ". " << availableClasses[idx];
                if (classClaimed[idx]) {
                    cout << " [ALREADY TAKEN BY PLAYER 1]";
                }
                cout << "\n";
            }
            cout << "Choice (1-" << availableClasses.size() << "): ";
            
            int classChoice;
            if (!(cin >> classChoice) || classChoice < 1 || classChoice > static_cast<int>(availableClasses.size())) {
                cin.clear();
                cin.ignore(10000, '\n'); 
                cout << "[!] Invalid class selection. Try again.\n";
                continue;
            }

            int selectedIndex = classChoice - 1;

            if (classClaimed[selectedIndex]) {
                cout << "[!] That class has already been selected! Please choose a unique path.\n";
                continue;
            }

            classClaimed[selectedIndex] = true;
            validSelection = true;
            cin.ignore(10000, '\n'); // Clean the buffer immediately after numeric entry!

            string chosenClass = availableClasses[selectedIndex];
            cout << "\nWelcome " << userName << " the " << chosenClass << "!\n";

            if (chosenClass == "Warrior") {
                players.push_back(Character(userName, "Warrior", 20, 80, 120, 50, 75, 0, 50));
            } else if (chosenClass == "Mage") {
                players.push_back(Character(userName, "Mage", 100, 30, 80, 60, 75, 1, 50));
            } else if (chosenClass == "Priest") {
                players.push_back(Character(userName, "Priest", 60, 40, 100, 40, 75, 0, 50));
            } else if (chosenClass == "Rogue") {
                players.push_back(Character(userName, "Rogue", 30, 50, 90, 90, 110, 2, 50));
            }
        }
    }
}

void GameEngine::postSelectionMenu() {
    bool inMenu = true;
    while (inMenu) {
        cout << "\n========================================================================\n";
        cout << "What would you like to do next?\n";
        cout << "1. Start the Adventure\n";
        cout << "2. See Character Stats\n";
        cout << "3. Leave Game (Exit to Main Menu)\n";
        cout << "Choice: ";

        int option;
        if (!(cin >> option)) {
            cin.clear();
            cin.ignore(10000, '\n'); 
            cout << "[!] Please select a valid option number.\n";
            continue;
        }

        switch (option) {
            case 1:
                startAdventure();
                inMenu = false;
                break;
            case 2:
                displayAllStats();
                break;
            case 3:
                cout << "\nReturning to the void. Game session terminated.\n";
                inMenu = false;
                break;
            default:
                cout << "[!] Invalid option selection.\n";
                break;
        }
    }
}

void GameEngine::displayAllStats() {
    cout << "\n--- CURRENT PARTY STATUS ---\n";
    for (size_t i = 0; i < players.size(); ++i) {
        cout << "\n[Player " << i + 1 << " Details]";
        players[i].showStats(); 
    }
}

void GameEngine::startAdventure() {
    cout << "\n========================================================================\n";
    cout << "            THE CHRONICLES BEGIN: DEPLOYING INTO LANDEREIEN            \n";
    cout << "========================================================================\n";

    bool playing = true;
    int day = 1;
    int maxDays = 80; // Raised so players can complete long academy tasks

    // Track a location and active state for each player in the party
    vector<string> playerLocations(players.size(), "Anderson_Farm");
    vector<bool> playerAliveStatus(players.size(), true);

    // 2. Main Active Game Loop
    while (playing) {
        // Track if at least one person is alive this turn
        bool anyoneAlive = false;

        // Loop through each player so they get their turn for the day
        for (size_t i = 0; i < players.size(); ++i) {
            
            // If the player is dead, skip their turn entirely
            if (players[i].getHP() <= 0) {
                if (playerAliveStatus[i]) {
                    cout << "\n========================================================================\n";
                    cout << "             !!! " << players[i].getName() << " HAS FALLEN !!!                                         \n";
                    cout << "========================================================================\n";
                    playerAliveStatus[i] = false;
                }
                continue; 
            }

            // At least one player is still alive to take a turn
            anyoneAlive = true;

            // Header to clarify whose turn it is if playing multiplayer
            if (isMultiplayer) {
                cout << "\n>>> " << players[i].getName() << "'s TURN (HP: " << players[i].getHP() << ") <<<\n";
            }

            bool endTurn = false;
            while (!endTurn) {
                cout << "\n------------------------------------------------------------------------\n";
                // Render the map and state from your Character.cpp file
                displayMenuFromFile(players[i], playerLocations[i], day, maxDays);
                
                int choice; 
                if (!(cin >> choice)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    continue;
                }
                cin.ignore(10000, '\n'); // Clear stream trailing keys

                if (choice == 1) {
                    string startingLocation = playerLocations[i];

                    // Step A: Handle Travel
                    MovementResult moveMove = handleMovement(players[i], playerLocations[i], day);

                    if (moveMove.updatedLocation == "CANCELED") {
                        cout << "Traveling canceled.\n";
                    } else {
                        // Save structural copy results back to engine state arrays
                        players[i] = moveMove.updatePlayer;
                        playerLocations[i] = moveMove.updatedLocation;
                        day = moveMove.updateDay; 

                        // FIXED: Changed 'player[i]' to 'players[i]'
                        MovementResult eventResult = npcInteractions(players[i], playerLocations[i], day);
                        players[i] = eventResult.updatePlayer;
                        playerLocations[i] = eventResult.updatedLocation;
                        day = eventResult.updateDay;

                        // Check if an event killed them right after arriving
                        if (players[i].getHP() <= 0) {
                            endTurn = true;
                        }
                    }
                }
                else if (choice == 2) {
                    // Rest up to finish out your day choice option
                    cout << players[i].getName() << " ends their day and rests...\n";
                    players[i].rest(0, 0); // Replenish stamina
                    endTurn = true; 
                }
                else {
                    cout << "\n[!] Invalid option selected!\n";
                }
            }
        } // End of Player For-Loop

        if (!anyoneAlive) {
            cout << "\nAll party members have fallen. Game Over!\n";
            playing = false;
            break;
        }
        day++;
        if (day > maxDays) {
            cout << "\nYou have reached the maximum limit of " << maxDays << " days! Time has run out.\n";
            playing = false;
        }
    } // End of While-Playing Loop
}

void GameEngine::run() {
    displayWelcomeScreen();
    configureGameMode();
    selectCharacters();
    postSelectionMenu();
}