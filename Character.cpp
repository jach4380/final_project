//RPG Midevil
#include "Character.h"
#include "Location.h"
#include <iostream> 
#include <fstream> 
#include <sstream> 
#include <string>
#include <cassert>
#include <cstdlib>
#include <vector>

using namespace std; 

Character::Character(string n, string c, int m, int s, int h, int sp){
    name = n; 
    className = c; 
    mana = m;        
    maxMana = m; 
    strength = s; 
    hp = h;          
    maxHP = h; 
    speed = sp; 
    gold = 30; 
    scrolls = 0; 
    isAlive = true;

    assert(hp > 0 && "Character must start with positive HP!");
    assert(mana >= 0 && "Mana cannot be negative!");
}

bool Character::loadFromConfig(string nameInput, string classTarget){
    ifstream file("characters.txt");
    if(!file.is_open()){
        cerr << "Error opening characters.txt file!\n";
        return false; 
    }

    string line; 
    while (getline(file, line)){
        if(line.empty() || line[0] == '#'); 
        stringstream ss(line); 
        string fileClassName; 
        ss >> fileClassName; 

        if(fileClassName == classTarget){
            name = nameInput; 
            className = fileClassName; 
            ss >> mana >> strength >> hp >> speed; 
            maxMana = mana; 
            maxHP = hp; 
            gold = 30 ; 
            scrolls = 0; 
            isAlive = true; 
            return true; 
        }
    }
    return false; 
}

string Character::getAbilityDescription(){
    if(className == "Warrior"){
        return "Shield Bash - Stuns and deals damage (-10 HP).";
    }
    else if(className == "Mage"){
        return "Vollangriff - A large blast of lightning (-80 HP)"; 
    }
    else if(className == "Cleric/Priest"){
        return "Holy Water - Heals all members and cleanses evil spirits (+40 HP and -40 HP)";
    }
    else if(className == "Rogue"){
        return "Shadowstrike - A guaranteed critical hit without taking damage (-100 HP)";
    }else{
        return "Unknown Class- No ability available.";
    }
}

void Character::useSpecialAbility(){
    if(className == "Warrior"){
        cout << name << " activates SHIELD BASH!" << endl;
    }
    else if(className == "Mage"){
        cout << name << " casts Vollangriff!" << endl;
    }
    else if(className == "Cleric/Priest"){
        cout << name << " baptizes with Holy Water!" << endl;
    }
    else if(className == "Rogue"){
        cout << name << " swiftly strikes with Shadowstrike!" << endl;
    }
}

void Character::modifyGold(int amount){
    gold += amount; 
    if(gold < 0){
        gold = 0; 
    }
}

void Character::addScroll(){
    scrolls++; 
}

string Character::getName(){
    return name; 
}
string Character::getClass(){
    return className; 
}
int Character::getHP(){
    return hp; 
}
int Character::getMana(){
    return mana;
}
void Character::showStats(){
    cout << "\n=====================" << endl;
    cout << name << " the " << className << endl;
    cout << "HP: " << hp << "/" << maxHP << endl;
    cout << "Mana: " << mana << endl;
    cout << "Strength: " << strength << endl;
    cout << "Speed: " << speed<< endl;
    cout << "Special Ability: " << getAbilityDescription() << endl;
    cout << endl;
    cout << "Gold: " << gold << endl;
    cout << "Scrolls: " << scrolls << " /7" << endl;
    cout << "=========================" << endl;
}
void Character::rest(int innCost){ 
    if(gold >= innCost){
        gold -= innCost; 
        hp = maxHP; 
        mana = maxMana; 
        cout << name << " rested and ate. HP and Mana fully replenished!" << endl;
    }else{
        cout << name << " doesn't have enought gold (" << gold << "/" << innCost <<"g) to rest here!" << endl;
    }
}

void Character::executeQuestEffects(string questType, int rewardGold, bool foundScroll){
    if(questType == "Hunting"){
        hp -= 25; 
        mana -= 10;
        cout << name << " lost 25 HP and 10 Mana clearing monsters." << endl;
        if(hp <= 0){
            hp = 0; 
            isAlive = false; 
            cout << name << " has fallen in combat!" << endl;
            return; 
        }
    }
    else if(questType == "School"){
        strength += 5; 
        maxMana += 15; 
        mana = maxMana; 
        cout << name << " studied hard! Stats permanently upgraded!" << endl;
    }
    else if(questType == "Cleaning"){
        cout << name << " completed chores smoothly. No health or mana depleted." << endl;
    }

    modifyGold(rewardGold);
    if(foundScroll){
        addScroll(); 
        cout << "✨" << name << " found a legendary Scroll! ✨" << endl;
    }
}

string Character::getNPCConfigHint(string locationName){
    ifstream file ("npcs.txt");
    if(!file.is_open()){
        return "No hints available."; 
    }

    string line; 
    while (getline(file, line)){
        if(line.empty() || line[0] == '#') continue; 
            stringstream ss(line);
            string currentLoc, npcName, hintText; 
            ss >> currentLoc >> npcName >> hintText; 
        if(currentLoc == locationName){
            for(size_t i = 0; i < hintText.length(); i++){
                if(hintText[i] == '-'){
                    hintText[i] = ' ';
                }
            }
            return npcName + "whispers: \"" + hintText + "\"";
        }
    }
    return "The locals don't have any advice for this zone.";
    
}

void Character::handleAdventureTurn(vector<Location> worldMap){
    cout << "\n--- Detination Board ---" << endl;
    for(size_t i = 0; i < worldMap.size(); i++){
        cout << (i + 1) << ". " << worldMap[i].name << " (Quest: " << worldMap[i].questType << ")" << endl;    
    }
    cout << "Choose destination (1-" << worldMap.size() << "): ";
    int locIdx; 
    cin >> locIdx; 
    locIdx--; 

    if(locIdx < 0 || locIdx >= (int)worldMap.size()){
        cout << "Invalid location selected! Turn skipped." << endl;
        return;
    }

    Location currentLoc = worldMap[locIdx];
    cout << "Traveling to " << currentLoc.name << endl;
}

void startAdventure(Character player){
    cout << "Your adventure to Ländereien awaits!" << endl;
    cout << "1. Continue with Adventure" << endl;
    cout << "2. See your stats" << endl;
    cout << "Choice: ";

    int select; 
    cin >> select; 

    if(select == 2){
        player.showStats(); 
    }
}

int main(){
    int choice; 
    string userName; 
    bool choosing = true; 

    cout << "Enter your character's name: ";
    cin >> userName; 

    while(choosing){
        cout << "Adventurer choose your character: " << endl;
        cout << "1. Warrior: Large HP, High Physical Strength" << endl;
        cout << "2. Mage: Large Pool of Mana, Powerful Magic Spells" << endl;
        cout << "3. Cleric/Priest: Balanced Stats, Healing and Little Combat" << endl;
        cout << "4. Rogue: Fast & Stealthy, deals Critical Damage" << endl;
        cout << "Choice (1-4): ";
        cin >> choice; 

        switch(choice){
            case 1: {
                cout << "Welcome " << userName << " the Warrior!" << endl;
                Warrior player(userName);
                choosing = false; 
                startAdventure(player);
                break; 
            }
            case 2:{ 
                cout << "Welcome " << userName << " the Mage!" << endl;
                Mage player(userName);
                choosing = false; 
                startAdventure(player);
                break;
            } 
            case 3: {
                cout << "Welcome " << userName << " the Priest!" << endl;
                Cleric player(userName);
                choosing = false; 
                startAdventure(player);
                break; 
            }
            case 4: {
                cout << "Welcome " << userName << " the Rogue!" << endl;
                Rogue player(userName);
                choosing = false; 
                startAdventure(player);
                break; 
            }
            default: 
                cout << "Invalid choice, please select a valid character." << endl;    
                break; 
        }
    }
    return 0; 
}