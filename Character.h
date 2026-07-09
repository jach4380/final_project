#ifndef CHARACTERS_H
#define CHARACTERS_H

#include <string> 
#include <iostream> 

using namespace std; 

class Character {
    private: 
        string name; 
        string className;
        int mana, strength, hp, maxMana, maxHP, speed;  
        bool isAlive; 
        int scrolls, gold; 

    public: 
        Character(string n, string c, int m, int s, int h, int sp);
        virtual ~Character() = default; 

        string getAbilityDescription(); 
        void useSpecialAbility(); 
        string getName();
        string getClass(); 
        int getHP(); 
        int getMana(); 
        int getGold(); 
        int getScrolls(); 

        void addGold(int amount); 
        void addScroll(); 
        void modifyHP(int amount); 
        void showStats(); 
        void rest(); 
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


#endif