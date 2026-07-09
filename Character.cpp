//RPG Midevil
#include "Character.h"
#include <iostream> 
#include <string>
#include <cassert>

using namespace std; 

Character::Character(string n, string c, int m, int s, int h, int sp){
    name = n; 
    className = c; 
    mana = m;        // Fixed comma operator
    maxMana = m; 
    strength = s; 
    hp = h;          // Fixed comma operator
    maxHP = h; 
    speed = sp; 
    gold = 30; 
    scrolls = 0; 
    isAlive = true;

    assert(hp > 0 && "Character must start with positive HP!");
    assert(mana >= 0 && "Mana cannot be negative!");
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
    cout << "=========================" << endl;
}
void Character::rest(){ 
    hp = maxHP; 
    mana = maxMana; 
    cout << name << " rested and ate. HP and Mana fully replenished!" << endl;
}

// Fixed: Added Class scopes to your subclass constructors
Warrior::Warrior(string n) : Character(n, "Warrior", 20, 80, 120, 50){}
Mage::Mage(string n) : Character(n, "Mage", 100, 15, 75, 60){}
Cleric::Cleric(string n) : Character(n, "Cleric/Priest", 60, 18, 90, 60){}
Rogue::Rogue(string n) : Character(n, "Rogue", 14, 10, 40, 80){}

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