#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

// arsnal struct for weapons
struct arsenal{
        string name;
        int dmg;
        int acu;
    };

// abstract some methods
class ArsenalActions{
    public:
    virtual void PrintArsenal() = 0;
    virtual void PrintArsenal(int index) = 0;
    virtual arsenal choose_weapon() = 0;
};

// parent class for robots
class Autobot : public ArsenalActions{
    private:

    string Name;
    int Health;
    arsenal Weapons[3];

    public:
    // initializing constructor
    Autobot(string name, int health){
        Name = name;
        Health = health;
    }

    // getters and setters for the private attribute
    void SetName(string name)
    {
        Name = name;
    }
    string GetName(){
        return Name;
    }
    void SetHealth(int health)
    {
        Health = health;
    }
    int GetHealth(){
        return Health;
    }
    void SetWeapons(arsenal weapons[])
    {
        for (int i = 0; i < 3; i++)
        {
            Weapons[i] = weapons[i];
        }
    }
    virtual arsenal* GetWeapons(){
        return Weapons;
    }

    virtual void Introduce(){
        cout << "I'm an autobot" << endl;
    }
    // print weapons
    void PrintArsenal(){
        arsenal* weapons = GetWeapons();
        for (int i = 0; i < 3; i++)
        {
            
            cout << weapons[i].name << " " << weapons[i].dmg << " " << weapons[i].acu << " " << endl;
        }
    }
    // overloading for printing specific weapon
    void PrintArsenal(int index){
        arsenal* weapons = GetWeapons();
        cout << weapons[index].name << endl;
    }

    // choosing random weapon each time
    arsenal choose_weapon(){
        arsenal* weapons = GetWeapons();
        int WeaponIndex = rand() % 3;
        return weapons[WeaponIndex];
    }
    //attacking and printing the states
    void attack(Autobot &target){
        arsenal SelectedWeapon = choose_weapon();
        int chance = rand() % 101;
        string state;
        if (chance <= SelectedWeapon.acu)
        {
            target.SetHealth(target.GetHealth() - SelectedWeapon.dmg);
            state = "hit";
        }
        else
            state = "miss";

        cout << GetName() << " used " << SelectedWeapon.name << 
            " and it is a " << state << ", opponents health is: " << target.GetHealth() 
            << endl;
    }
};
//child class
class Optimus: public Autobot{
    public:
    Optimus(string name, int health) : Autobot(name, health) {}
    void Introduce() override {
        cout << "I'm Optimus Prime" << endl;
    }
};
//child class
class Megatron: public Autobot{
    public:
    Megatron(string name, int health) : Autobot(name, health) {}
    void Introduce() override {
        cout << "I'm Megatron" << endl;
    }
};

// function to start fighting
int fight(Autobot &bot1, Autobot &bot2)
{
    //while both are alive keep fighting
    while (bot1.GetHealth() > 0 && bot2.GetHealth() > 0)
    {
        bot1.attack(bot2); // attack #1
        if (bot2.GetHealth() <= 0) // if the other one is dead print the winner
        {
            cout << "\t\t\t\t ///////////// \n" << "Winner is " << bot1.GetName() 
            << ", his health: " << bot1.GetHealth() << ". The opponent, " 
            << bot2.GetName() << "'s health: " << bot2.GetHealth() <<endl;

            return 1;
        }
        bot2.attack(bot1); // attack #2
    }
    // print other winner if the first bot dies
    cout << "\t\t\t\t ///////////// \n" << "Winner is " << bot2.GetName() 
    << ", his health: " << bot2.GetHealth()<< ". The opponent, " 
    << bot1.GetName() << "'s health: " << bot1.GetHealth() <<endl;
    return 1;
}

int main (void){
    // for RNG in choosing weapons
    srand(time(0));
    //weapons of each bot
    arsenal OptimusArsenal[] = {{"Ion rifle", 6, 100}, 
                                {"Energon swords", 12, 80},
                                {"Shoulder canon", 45, 25} 
                            };
                            
    arsenal MegatronArsenal[] = {{"Fusion Cannon", 9, 90}, 
                                {"Fusion Sword", 18, 70},
                                {"Tank Mode", 60, 15} 
                            };
    // calling the bots
    Optimus bot1 = Optimus("Optimus Prime", 100);
    Megatron bot2 = Megatron("Megatron", 100);
    // setting their weapons
    bot1.SetWeapons(OptimusArsenal);
    bot2.SetWeapons(MegatronArsenal);
    // fighting
    fight(bot1, bot2);
}