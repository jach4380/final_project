//RPG Midevil
#include "Character.h"
#include "RiddleManager.h"
#include <iostream> 
#include <fstream> 
#include <sstream> 
#include <string>
#include <cstdlib>
#include <vector>

using namespace std; 

Character::Character(string n, string c, int m, int s, int h, int sp, int startGold, int startHints, int st){
    name = n; 
    className = c; 
    mana = m;        
    maxMana = m; 
    strength = s; 
    hp = h;
    maxHP = h;           
    speed = sp; 
    gold = startGold; 
    scrolls = 0; 
    hints = startHints; 
    isAlive = true;
    isSick = false; 
    isPoisoned = false; 
    daysSickPoisoned = 0; 
    stamina = st; 

    academyCompleted = false;
    vineyardCompleted = false;
    huntingCompleted = false;
}


void Character::modifyGold(int amount){
    gold += amount; 
    if(gold < 0){
        gold = 0; 
    }
}
void Character::modifyHP(int amount){
    hp += amount; 
    if(hp > maxHP){
        hp = maxHP; 
    }
    if(hp <= 0){
        hp = 0; 
        isAlive = false; 
    }
}
void Character::modifyStamina(int amount) {
    stamina += amount;
    // Assuming your maximum stamina cap is 50 based on your main function setup
    if (stamina > 50) {
        stamina = 50;
    }
    if (stamina < 0) {
        stamina = 0;
    }
}

void Character::addScroll(int amount){
    scrolls += amount; 
}
void Character::useHint(){
    if(hints > 0){
        hints--; 
    }
}
void Character::addHints(int count){
    hints += count;
}
void Character::reduceStamina(int amount){
    stamina -= amount; 
    if (stamina < 0){
        stamina = 0;
    }
}
void Character::reduceHP(int amount) {
    hp -= amount; 
    
    // Safety check: Don't let HP drop below 0
    if (hp <= 0) {
        hp = 0; 
        isAlive = false; // Mark the player as dead[cite: 1]
    }
}

void Character::rest(int innCost, int days){ 
    if(gold >= innCost){
        gold -= innCost; 
        hp = maxHP;
        stamina = 50;
        cout << name << " rested and ate. HP and Mana fully replenished!" << endl;
    }else{
        cout << name << " doesn't have enought gold (" << gold << "/" << innCost <<"g) to rest here!" << endl;
    }
}

void Character::showStats() {
    cout << "\n--- " << name << " the " << className << " ---" << endl;
    cout << "HP: " << hp << " / " << maxHP << endl;
    cout << "Mana: " << mana << " / " << maxMana << endl;
    cout << "Strength: " << strength << endl;
    cout << "Speed: " << speed << endl;
    cout << "Gold: " << gold << "g" << endl;
    cout << "Scrolls: " << scrolls << " / 7" << endl;
    cout << "Hints available: " << hints << endl;
    cout << "Stamina: " << stamina << " / 50" << endl;
}


string cleanString(std::string str) {
    while (!str.empty() && (str.back() == '\r' || str.back() == '\n' || str.back() == ' ')) {
        str.pop_back(); // Chop off the hidden characters from our local copy
    }
    return str; // Return the cleaned copy by value
}


// Character and currentLocation are now passed by value (copied)
void displayMenuFromFile(Character player, std::string currentLocation, int day, int maxDays) {
    // 1. Print the Hardcoded Stats Header using Player Getters[cite: 3]
    cout << "========================================================================\n";
    cout << "                           THE FINAL BUNDLE\n";
    cout << "========================================================================\n\n";

    cout << "Day: " << day << " / " << maxDays 
              << "          Stamina: " << player.getStamina() 
              << "          Money: " << player.getGold() << "g\n";
    cout << "Location: " << currentLocation << "\n";
    cout << "Scroll Progress: " << player.getScrolls() << " / 7 scrolls obtained\n\n";

// 2. Read and dynamically update the Map from map.txt
    ifstream mapFile("map.txt");
    if (!mapFile.is_open()) {
        cerr << "Error: Could not open map.txt!\n";
    } else {
        string line;
        while (getline(mapFile, line)) {
            // If the line contains the player's current location, append the asterisk
            size_t pos = line.find(currentLocation);
            if (pos != string::npos) {
                // Inserts the '*' right after the location name
                line.insert(pos + currentLocation.length(), "*");
            }
            cout << line << "\n";
        }
        mapFile.close();
    }

    cout << "\nInventory:\n";

    bool hasItems = false; 

    if(player.getHints() > 0){
        cout << player.getHints() << "x Hints\n";
        hasItems = true; 
    }
    if(player.getScrolls() > 0){
        cout << player.getScrolls() << "x Scroll(s)\n";
        hasItems = true; 
    }
    if(!hasItems){
        cout << " (Empty)\n";
    }

    cout<< endl;

    cout << "What would you like to do?\n";
    cout << "1. Move to another location\n";
    cout << "2. End day\n";
    cout << "Choice: ";  
}

MovementResult handleMovement(Character player, string currentLocation, int currentDay){
    MovementResult result{player, currentLocation, currentDay}; 
    
    vector<string> validLocations = {"Town_Square", "Oakhaven_Inn", "Anderson_Farm", "Rheingaus_Vineyard", "Norms_Castle", "Smokey_Forest",
     "Garnz_Beach", "Magic_Academy", "Monsters_Den","Schwer_Mountains",  "Demon_Castle"};

        if(player.getStamina() < 10){
            cout << "You are too tired to travel! rest to recover stamina." << endl;
            return result; 
        }
    cout << "Where would you like to travel? (Type the exact name): ";
    string destination; 
    getline(cin, destination);
    destination = cleanString(destination);

    int currentIndex = -1; 
    int destIndex = -1; 

    for(size_t i = 0; i < validLocations.size(); i++) {
        if (validLocations[i] == currentLocation) {
            currentIndex = static_cast<int>(i);
        }
        if (validLocations[i] == destination) {
            destIndex = static_cast<int>(i);
        }
    }

    if(destIndex == -1){
        cout << "Invalid location name! Traveling canceled." << endl;
        return result; 
    }
    if (currentIndex == destIndex) {
        cout << "You are already at " << destination << "!" << endl;
        return result;
    }

    int steps = destIndex - currentIndex; 
    if(steps < 0){
        steps = -steps; //want to keep positive steps
    }

    int staminaCost = steps * 5; 

    if(player.getStamina() < staminaCost){
        cout << "You don't have enough stamina! This trip requires " 
             << staminaCost << " Stamina, but you only have " 
             << player.getStamina() << endl;

        return result; 
    }

    result.updatedLocation = destination; 
    result.updatePlayer.reduceStamina(staminaCost);
    cout << "Successfully traveled to " << destination << "! Passed through " 
         << steps << " location(s). (-" << staminaCost << " Stamina)" << endl;

    return result;
}

MovementResult npcInteractions(Character player, string currentLocation, int currentDay) {
    MovementResult result{player, currentLocation, currentDay};
    
    //REGION LOCK GATES
    if ((currentLocation == "Schwer_Mountains" || currentLocation == "Garnz_Beach") && currentDay < 50) {
        cout << "This region is magically locked until Day 50! You are forced back to Town_Square." << endl;
        result.updatedLocation = "Town_Square";
        return result;
    }
    if (currentLocation == "Demon_Castle" && player.getScrolls() < 7) {
        cout << "The Demon King's Castle gates are sealed! You need all 7 scrolls to enter. You are forced back to Town_Square." << endl;
        result.updatedLocation = "Town_Square";
        return result;
    }

    //TASK REPETITION GUARD (Extra Credit??)
    if (currentLocation == "Magic_Academy" && result.updatePlayer.getScrolls() >= 2) {
        cout << "\n==================================================\n";
        cout << "Genau the Professor smiles at you:\n";
        cout << "\"Ah, my star graduate! You have already completed my course.\"\n";
        cout << "==================================================\n";
        return result;
    }
    if (currentLocation == "Rheingaus_Vineyard" && result.updatePlayer.isVineyardDone()) {
        cout << "\n==================================================\n";
        cout << "Rheingaus the Vintner smiles and says:\n";
        cout << "\"The wine press is clean and the bottles are full! Thank you for your help.\"\n";
        cout << "==================================================\n";
        return result;
    }
    if ((currentLocation == "Smokey_Forest" || currentLocation == "Monsters_Den") && result.updatePlayer.isHuntDone()) {
        cout << "\n==================================================\n";
        cout << "The area is quiet. The monsters have been completely cleared out!\n";
        cout << "==================================================\n";
        return result;
    }

    //FILE READING LOGIC
    ifstream file("npcs.txt");
    if (!file.is_open()) {
        cout << "The area is quiet. (Could not open npcs.txt)";
        return result;
    }

    string line;
    string npcName = "";
    string greeting = "";
    bool npcFound = false;

    // Parsing npc.txt using the '|' delimiter
    while (getline(file, line)) {
        line = cleanString(line);
        if (line.empty()) continue;

        stringstream ss(line);
        string fileLocation, fileNPC, fileGreeting;

        getline(ss, fileLocation, '|');
        getline(ss, fileNPC, '|');
        getline(ss, fileGreeting, '|');

        fileLocation = cleanString(fileLocation);
        fileNPC = cleanString(fileNPC);
        fileGreeting = cleanString(fileGreeting);

        // Check if line belongs to the player's current location
        if (fileLocation == currentLocation) {
            npcName = fileNPC;
            greeting = fileGreeting;
            npcFound = true;
            break; 
        }
    }
    file.close();

    if (!npcFound) {
        cout << "The area is quiet. No one is around." << endl;
        return result;
    }

    cout << endl;
    // NPC DIALOGUE
    cout << "\n==================================================\n";
    cout << npcName << " says: \"" << greeting << "\"\n";
    cout << "==================================================\n";

    cin.clear();

    bool interacting = true; 

    //NPC MECHANICS
    if (npcName == "Lector the Inn Keeper") {
        while(interacting){
        cout << "1. Stay at the Inn (Restore HP/MANA/Stamina) [Cost: 10 Gold]\n2. Leave\nChoice: ";
        int opt; cin >> opt;cin.ignore(10000, '\n');
        if (opt == 1){ 
            result.updatePlayer.rest(10, 1);
            }else if(opt == 2){
                cout << "You bid farewell to Lector.\n";
                interacting = false; 
            }else{
                cout << "Invalid choice. You walk away." << endl;
            }
        }
    }
    else if (npcName == "Norm the Castellan") {
        while(interacting){
        cout << "1. Inquire about bounties\n2. Leave\nChoice: ";
        int opt; cin >> opt;
        if (opt == 1) {
            cout << "Norm orders: \"Travel to the:\n 1. Smokey Forest and defeat the rasants\n2. Monsters Den to defeat the fetzigs\n 3. Leave\nI want them eradicated! Then go to the Demon King and defeat him!\"\n";
            cout << "So what's your choice?" << endl;
            int choice; cin >> choice; 
            if(choice == 1){
                cout << "Yessir! I'll destory those rasants!" << endl;
            }else if(choice == 2){
                cout << "Yessir! I'll destory those fetzigs!" << endl;
            }else if(choice == 3){
                cout << "You bow and say, 'Sorry sir, I'm not your hero.'" << endl;
            }else{
                cout << "Invalid option" << endl;
            }
        }else if(opt == 2){
            cout << "You salute the Castellan and head out.\n";
            interacting = false; 
        }else{
            cout << "Invalid choice. Norm glares at you as you are silently not taking orders.\n";
            interacting = false; 
            }
        }
    }
    else if (npcName == "Helferin the Shopkeeper") {
        while(interacting){
        cout << "1. Buy a Hint (10 Gold)\n2. Buy a Scroll (80 Gold)\n3. Leave\nChoice: ";
        int opt; cin >> opt;
        if (opt == 1) {
            if (player.getGold() >= 10) {
                result.updatePlayer.modifyGold(-10);
                result.updatePlayer.addHints(1);
                cout << "Bought 1 Hint!\n";
            }else{ cout << "Not enough gold!\n";}
        } else if (opt == 2) {
            if (player.getGold() >= 80) {
                result.updatePlayer.modifyGold(-80);
                result.updatePlayer.addScroll(1);
                cout << "Bought 1 Ancient Scroll!\n";
            } else {cout << "Not enough gold!\n";}
        }else if(opt == 3){
            cout << "\"Come back when you have more gold!\" Helferin says.\n";
            interacting = false; 
        }else{
            cout << "Invalid choice. You start window shopping";
            interacting = false; 
        }
    }
 }

    else if (npcName == "Genau the Professor") {
        while(interacting){
        cout << "Requirements: 120 Gold & 50 Days dedicated study time.\nReward: 2 Ancient Scrolls.\n";
        cout << "1. Enroll in the Academy Course\n2. Leave\nChoice: ";
        int opt; cin >> opt;
        if (opt == 1) {
            if (player.getGold() < 120) {
                cout << "You lack the tuition fee of 120 gold!\n";
            } else {
                result.updatePlayer.modifyGold(-120);
                currentDay += 50; 
                
                cout << "\n--- 50 Days of Grueling Study Pass By... ---\n";
                cout << "It is now exam day! Answer 10 questions. You need 7/10 to pass.\n";
                
                RiddleManager riddleManager;
                    int correctAnswers = 0;
                    int totalRiddlesToAsk = 3; // Choose how many riddles make up the exam

                    for (int i = 0; i < totalRiddlesToAsk; i++) {
                        // askRiddle returns a RiddleResult struct containing success status & mutated player state
                        RiddleResult riddleRound = riddleManager.askRiddle(result.updatePlayer);
                        result.updatePlayer = riddleRound.playerState; // Keep player hints updated

                        if (riddleRound.isCorrect) {
                            correctAnswers++;
                        }
                    }
                
                cout << "\nExam Finished! Score: " << correctAnswers << "/10\n";
                if (correctAnswers >= 7) {
                    cout << "Congratulations! Professor Genau hands you 2 Scrolls.\n";
                    result.updatePlayer.addScroll(2);
                } else {
                    cout << "You failed the exam! No scrolls awarded.\n";
                    interacting = false; 
                }
            }
        }else if(opt == 2){
            cout << "You decide that academic life isn't for you righ now.\n";
            interacting = false; 
        }else{
            cout << "Invalid choice. Professor Genau sighs and returns to his books.\n";
            interacting = false; 
            }
        }
    }
    else if (npcName == "Rheingaus the Vintner") {
        while(interacting){
        if(result.updatePlayer.isVineyardDone()){
            cout << "\nYou've already helped make wine today! Go rest up in the pub!\n";
        }

        cout << "1. Help make wine (Gain 10 Gold, Lose 10 Stamina)\n2. Visit the Pub (Restore 15 Stamina) [Cost: 4 Gold]\n3. Leave\nChoice: ";
        int opt; cin >> opt;
        if (opt == 1) {
            if(result.updatePlayer.isVineyardDone()){
                cout << "The wine press is already clean! You cannot work right now.\n\n";
            }
            else if (player.getStamina() >= 10) {
                result.updatePlayer.reduceStamina(10);
                result.updatePlayer.modifyGold(5);
                result.updatePlayer.setVineyardDone();
                cout << "You worked hard stomping grapes! Earned 10 Gold.\n";
            } else {cout << "Too exhausted to work!\n";}
        } else if (opt == 2) {
            if (player.getGold() >= 4) {
                result.updatePlayer.modifyGold(-4);
                result.updatePlayer.modifyStamina(15);
                cout << "Refreshed by local brew! (+15 Stamina)\n";
            } else {cout << "Not enough gold!\n";}
        }else if(opt == 3){
            cout << "You head back to the vineyard roads.\n";
            interacting = false; 
        }else{
            cout << "Invalid choice. You wander around the vineyard.\n";
            interacting = false; 
        }
        }
    }
    else if (npcName == "Rasant Beast" || npcName == "Fetzig Monster") {
        while (interacting) {
            cout << "A wild " << npcName << " blocks your path! (Your current HP: " << result.updatePlayer.getHP() << ")\n";
            cout << "1. Fight the Monster\n2. Flee\nChoice: ";
            int opt; cin >> opt;

            if (opt == 1) {
                cout << "\n--- ENGAGING IN COMBAT ---\n";
                cout << "The " << npcName << " lunges at you and strikes a heavy blow!\n";
                
                // --- DAMAGE DEALING CONDITION ---
                // Reduce player's HP (adjust the number to whatever difficulty you want!)
                // (Note: Replace with your actual HP deduction method, e.g., reduceHP(60) or modifyHP(-60))
                result.updatePlayer.reduceHP(60); 
                
                cout << "You took 60 damage! Remaining HP: " << result.updatePlayer.getHP() << "\n";

                // --- DEATH CHECK INSIDE BATTLE ---
                if (result.updatePlayer.getHP() <= 0) {
                    cout << "The blow was fatal! You collapse onto the cold ground...\n";
                    interacting = false; // Ends the battle loop so we can return to main()
                } 
                else {
                    // Player survived and wins the fight!
                    cout << "You grit your teeth, swing your weapon, and vanquish the " << npcName << "!\n";
                    cout << "[✓] You found 1 Ancient Scroll on its remains!\n\n";
                    
                    result.updatePlayer.addScroll(1);
                    result.updatePlayer.setHuntDone(); // Marks hunt as complete
                    interacting = false; 
                }
            } 
            else if (opt == 2) {
                cout << "You turn and run away safely!\n";
                interacting = false;
            } 
            else {
                cout << "Invalid choice. The beast growls as you hesitate.\n";
            }
        }
    }
    else if (npcName == "The Demon King") {
        cout << "What is the capital of C++? \n1. Bjarne Stroustrup\n2. Object Oriented\nChoice: ";
        int ans; cin >> ans;
        if (ans == 1) {
            cout << "\n[✓] \"IMPOSSIBLE!\" screams the Demon King as his mind shatters. YOU WIN THE GAME!\n";
            exit(0);
        } else {
            cout << "[X] WRONG! The Demon King blasts you back.\n";
        }
    }

    return result;
}


// void startAdventure(Character player){
//     cout << "Your adventure to Ländereien awaits!" << endl;
//     cout << "1. Continue with Adventure" << endl;
//     cout << "2. See your stats" << endl;
//     cout << "Choice: ";

//     int select; 
//     cin >> select; 

//     if(select == 2){
//         player.showStats(); 
//     }
// }

// int main(){
    // int choice; 
    // string userName; 
    // bool choosing = true; 

    // cout << "Enter your character's name: ";
    // cin >> userName; 

    // while(choosing){
    //     cout << "Adventurer choose your character: " << endl;
    //     cout << "1. Warrior: Large HP, High Physical Strength" << endl;
    //     cout << "2. Mage: Large Pool of Mana, Powerful Magic Spells" << endl;
    //     cout << "3. Cleric/Priest: Balanced Stats, Healing and Little Combat" << endl;
    //     cout << "4. Rogue: Fast & Stealthy, deals Critical Damage" << endl;
    //     cout << "Choice (1-4): ";
    //     cin >> choice; 

    //     switch(choice){
    //         case 1: {
    //             cout << "Welcome " << userName << " the Warrior!" << endl;
    //             Warrior player(userName);
    //             choosing = false; 
    //             startAdventure(player);
    //             break; 
    //         }
    //         case 2:{ 
    //             cout << "Welcome " << userName << " the Mage!" << endl;
    //             Mage player(userName);
    //             choosing = false; 
    //             startAdventure(player);
    //             break;
    //         } 
    //         case 3: {
    //             cout << "Welcome " << userName << " the Priest!" << endl;
    //             Cleric player(userName);
    //             choosing = false; 
    //             startAdventure(player);
    //             break; 
    //         }
    //         case 4: {
    //             cout << "Welcome " << userName << " the Rogue!" << endl;
    //             Rogue player(userName);
    //             choosing = false; 
    //             startAdventure(player);
    //             break; 
    //         }
    //         default: 
    //             cout << "Invalid choice, please select a valid character." << endl;    
    //             break; 
    //     }
    // }

     // 1. Create our player with initial values (including 50 stamina)
//     Character testPlayer("Hero", "Warrior", 20, 80, 120, 50, 75, 0, 50); 

//     // 2. Initialize tracking variables
//     bool playing = true; 
//     string currentLocation = "Anderson_Farm";
//     int maxDays = 100; // Raised from 7 to 100 so players can complete the 50-day course!
//     int day = 1;


//     // 3. Start the game loop
//     while (playing) {
//         cout << "\n------------------------------------------------------------------------\n";

//          displayMenuFromFile(testPlayer, currentLocation, day, maxDays);
        
//         int choice; 
//         cin >> choice; 
        

//         if (choice == 1) {
//             cin.ignore(10000, '\n');

//             string startingLocation = currentLocation; 
//             // Step A: Move the character (Pass-by-value, drops 5 stamina per location step)
//             MovementResult moveMove = handleMovement(testPlayer, currentLocation, day);

//             if(moveMove.updatedLocation == "CANCELED"){
//                 cout << "Traveling cancled.\n";
//             }else{
//             testPlayer = moveMove.updatePlayer;
//             currentLocation = moveMove.updatedLocation;
//             day = moveMove.updateDay; 

//              cout << "\n------------------------------------------------------------------------\n";

//             displayMenuFromFile(testPlayer, currentLocation, day, maxDays);
        
//             MovementResult eventResult = npcInteractions(testPlayer, currentLocation, day);
//             testPlayer = eventResult.updatePlayer;
//             currentLocation = eventResult.updatedLocation;
//             day = eventResult.updateDay;
//             }

//             if(currentLocation != startingLocation){
                
//             // Step C: Run the delimiter-parsed file interactions for the new spot

//             }

//         }
//         else if (choice == 4) {
//             cout << "Ending the day... Resting on the road.\n";
//             day++; 
//             testPlayer.rest(0,0);
//             cout << "A new day dawns! Your stamina has been restored.\n";
//             if (day > maxDays) {
//                 cout << "\n[X] GAME OVER: You ran out of days to collect the 7 scrolls!\n";
//                 playing = false;
//             }
//         } 
//         else if (choice == 2 || choice == 3) {
//             cout << "\n[i] Inventory/Bundle display features belong in GameEngine.cpp.\n";
//         }
//         else {
//             cout << "\n[!] Invalid option selected from the main menu!\n";
//         }
//     }

//     return 0;
// }