//RPG Mideavil
#include <iostream> 
#include <vector>
#include <string> 

using namespace std; 

class Character{
    private: 
        string name; 
        string className;
        int mana, strength, hp, maxMana, maxHP, speed;  
        bool isAlive; 


    public: 
        Character(string n, string c, int m, int s, int h, int sp){
            name = n;
            className = c;
            mana = m;
            maxMana = m;  
            strength = s; 
            hp = h; 
            maxHP = h; 
            speed = sp;

        } 
        string getAbilityDescription(){
            if(className == "Warrior"){
                return "Shield Bash - Stuns and deals damage (-10 HP).";
            }
            else if(className == "Mage"){
                return "Vollangriff - A large blast of lightning (-80 HP)"; 
            }
            else if(className == "Cleric/Priest"){
                return "Holy Water - Heals all party members and cleanses evil spirits (+40 HP and -40 HP)";
            }
            else if(className == "Rogue"){
                return "Shadowstrike - A guaranteed critial hit without taking any damage (-100 HP)";
            }else{
                return "Unknown Class- No ability available.";
            }
    }
        void useSpecialAbility(){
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
        void showStats(){
            cout << "\n=====================" << endl;
            cout << name << " the " << className << endl;
            cout << "HP: " << hp << "/" << maxHP << endl;
            cout << "Mana: " << mana << endl;
            cout << "Strength: " << strength << endl;
            cout << "Speed: " << speed<< endl;
            cout << "Special Ability: " << getAbilityDescription() << endl;
            cout << "=========================" << endl;
        }
        void rest(){ //rest can mean sleeping and eating
            hp = maxHP; 
            mana = maxMana; 
        }
};


class Warrior : public Character{
    public: 
    Warrior(string n) : Character(n, "Warrior", 20, 80, 120, 50){}

};


class Mage : public Character{
    public: 
    Mage(string n) : Character(n, "Mage", 100, 15, 75, 60){}
};

class Cleric : public Character{
    public: 
    Cleric(string n) : Character(n, "Cleric/Priest", 60, 18, 90, 60){}

};

class Rogue : public Character{
    public: 
    Rogue(string n) : Character(n, "Rogue", 14, 10, 40, 80){}
};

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
    cout << "Adenturer choose your character: " << endl;
    cout << "1. Warrior: Large HP, High Physical Strength" << endl;
    cout << "2. Mage: Large Pool of Mana, Powerful Magic Spells" << endl;
    cout << "3. Cleric/Priest: Balanced Stats, Healing and Little Combat" << endl;
    cout << "4. Rogue: Fast & Stealthy, deals Critial Damage" << endl;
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
            cout << "Welcome " << userName << " the Mage!" << endl;;
            Mage player(userName);
            choosing = false; 
            startAdventure(player);
            break;
        } 
        case 3: {
            cout << "Welcome " << userName << " the Priest!" << endl;;
            Cleric player(userName);
            choosing = false; 
            startAdventure(player);
            break; 
        }
        case 4: {
            cout << "Welcome " << userName << " the Rogue!" << endl;;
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