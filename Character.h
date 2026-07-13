#ifndef CHARACTERS_H
#define CHARACTERS_H

#include <string> 
#include <iostream> 
#include <vector>
#include "Location.h"

using namespace std; 

class Character {
    private: 
        string name; 
        string className;
        int mana, strength, hp, maxMana, maxHP, speed;  
        bool isAlive; 
        int scrolls, gold; 
        string specialAbility; 

        bool askRiddleQuestion(); 
        string getNPCConfigHint(string locationName);

    public: 
        Character(string n, string c, int m, int s, int h, int sp);
        virtual ~Character() = default; 

        bool loadFromConfig(string nameInput, string classTarget);
        string getAbilityDescription(); 
        void useSpecialAbility(); 

        string getName(){
            return name; 
        }
        string getClass(){
            return className; 
        } 
        int getHP(){
            return hp;
        } 
        int getMana(){
            return mana; 
        }
        int getGold(){
            return gold; 
        } 
        int getScrolls(){
            return scrolls; 
        } 
        bool getIsAlive(){
            return isAlive;
        }

        void modifyGold(int amount);
        void modifyHP(int amount); 
        void addScroll(); 
        void executeQuestEffects(string questType, int rewardGold, bool foundScroll); 
        void showStats(); 
        void rest(int innCost); 

        void handleAdventureTurn(vector<Location> worldMap);
};

class Warrior : public Character {
    public: 
    Warrior(string n);
};

class Mage : public Character {
    public: 
    Mage(string n);
};

class Cleric : public Character{
    public: 
    Cleric(string n);
};

class Rogue : public Character{
    public: 
    Rogue(string n);
};

struct Location{
    string name; 
    int innCost; 
    int shopScrollChance; 
    string questType; 
    int rewardGold; 
};

#endif