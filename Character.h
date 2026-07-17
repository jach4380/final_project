#ifndef CHARACTERS_H
#define CHARACTERS_H

#include <string> 
#include <iostream> 
#include <vector>

using namespace std; 


class Character {
    private: 
        string name; 
        string className;
        int mana, strength, hp, maxMana, maxHP, speed, stamina, maxStamina;  
        bool isAlive, isSick, isPoisoned; 
        int scrolls, gold; 
        int hints; 
        int daysSickPoisoned; 

        //Potential extra credit
        bool academyCompleted; 
        bool vineyardCompleted; 
        bool huntingCompleted; 

        
    public: 
        Character(string n, string c, int m, int s, int h, int sp, int startGold, int startHints, int st);
        string getName(){
            return name; 
        }
        string getClass(){
            return className; 
        } 
        int getHP(){
            return hp;
        } 
        int getStamina(){
            return stamina;
        }
        int getGold(){
            return gold; 
        } 
        int getScrolls(){
            return scrolls; 
        } 
        int getHints(){
            return hints; 
        }
        bool getIsAlive(){
            return isAlive;
        }
        bool getIsSick(){
            return isSick; 
        }
        bool getIsPoisoned(){
            return isPoisoned; 
        }

        

        void modifyGold(int amount);
        void modifyHP(int amount); 
        void modifyStamina(int amount);
        void reduceStamina(int amount); 
        void addScroll(int amount); 
        void useHint(); 
        void addHints(int count); 
        void contractSickness(); 
        void cureStatus(); 
        void illnessDays(); 
        bool checkSurvival(); 
        void showStats(); 
        void rest(int innCost, int days); 
        void useSnack(string snack);

        bool isAcaDone(){return academyCompleted;}
        bool isVineyardDone(){return vineyardCompleted;}
        bool isHuntDone(){return huntingCompleted;}

        void setAcaDone(){academyCompleted = true; }
        void setVineyardDone(){vineyardCompleted = true;}
        void setHuntDone(){huntingCompleted = true;}

        void displayMenuFromFile(Character player, string currentLocation, int day, int maxDays);
        void reduceHP(int amount);
        // void handleAdventureTurn(vector<Location> worldMap);


};

class Location; 
struct MovementResult{
    class Character updatePlayer; 
    string updatedLocation; 
    int updateDay;
};

// class Warrior : public Character {
//     public: 
//     Warrior(string n);
// };

// class Mage : public Character {
//     public: 
//     Mage(string n);
// };

// class Cleric : public Character{
//     public: 
//     Cleric(string n);
// };

// class Rogue : public Character{
//     public: 
//     Rogue(string n);
// };



#endif