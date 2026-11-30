//*********************************************************
// 
// PROJECT [REDACTED]
//
// Project contributors: Haylie Burlin, Sam Clements, Diazen Chen
// Version: 1.2
//*********************************************************/

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <vector>

using namespace std;
double num_valid(string& input_valid, bool, bool);      //integer input validation
double scientistLevelOne(double input_valid);           // scientist playthrough
double zombie(double input_valid);                      // zombie little mini game?

//===================================================================sc
//    Class establishment V V V

int damageStorage = 0;
int damageCount = 0;
int weaponCount = 0;

class player; //Establishment of player class so that item class works
//=======================================================
class item {
private:
    string itemName;
    int itemAmmo = 0;
    int itemHeal = 0;
    int itemDamage = 0;
    int itemDefense = 0;
public:
    void setItemName(string tempName) {
        itemName = tempName;
    }
    string getItemName() {
        return itemName;
    }
    //=======================================================
    void setItemHealAmount(int heal) {
        itemHeal = heal;
    }
    int getHealAmount() {
        return itemHeal;
    }
    //=======================================================
    void setItemDamage(int maxDmg) {
        itemDamage = maxDmg;
    }
    int getItemDamage() {
        return itemDamage;
    }
    //=======================================================
    void setItemDefense(int maxDef) {
        itemDefense = maxDef;
    }
    int getItemDefense() {
        return itemDefense;
    }
    //=======================================================
    void useHealItem(player& person);
    //=======================================================
    void useDefenseItem(player& person);
    //=======================================================
    void equipNewWeapon(player& person);
    //=======================================================
};
class player {
private:
    //=======================================================
    string playerName;
    //=======================================================
    int maxHealth = 100;
    int currentHealth = 100;
    //=======================================================
    int playerMaxDefense = 0;
    //=======================================================
    int playerMaxDamage = 5;
    //=======================================================
    vector<item>playerInventory;
    int soundLevel = 0;
    int attackChance = 5;
public:
    //=======================================================
    void birthName(string name) {
        playerName = name;
    }
    string getName() {
        return playerName;
    }
    //=======================================================
    void displayStats() {
        cout << playerName << "'s stats" << endl;
        cout << "Player health: " << currentHealth << "/" << maxHealth << endl;
        cout << "Player defense: " << playerMaxDefense << endl;
        cout << "Player damage: " << playerMaxDamage << endl;
    }
    //=======================================================
    void modifyMaxHealth(int amount) {
        maxHealth += amount;
    }
    int getMaxHealth() {
        return maxHealth;
    }
    void modifyCurrentHealthHeal(int amount) {
        currentHealth += amount;
    }
    void modifyCurrentHealthDamage(int amount) {
        int trueDamage = 0;
        trueDamage = amount - playerMaxDefense;
        while (trueDamage < 0) {
            trueDamage++;
        }
        currentHealth -= trueDamage;
    }
    int getCurrentHealth() {
        return currentHealth;
    }
    //=======================================================
    void modifyPlayerDefense(int amount) {
        playerMaxDefense += amount;
    }
    int getPlayerDefense() {
        return playerMaxDefense;
    }
    //=======================================================
    void modifyMaxDamage(int amount) {
        playerMaxDamage += amount;
    }
    int getMaxDamage() {
        return playerMaxDamage;
    }
    //=======================================================
    void modifySound(int amount) {
        soundLevel += amount;                                    //  <--
        attackChance += soundLevel;

        while (attackChance < 0) {
            attackChance++;                                      //  <-- This section is experimental, may not be in final product.
        }
    }
    int getSoundLevel() {
        return soundLevel;                                      //   <--
    }
    int getAttackChance() {
        return attackChance;
    }
    //=======================================================
    bool attackCheck() {
        bool attack = false;
        int samplePaper = rand() % 100 + 1; //Those who know
        if (samplePaper <= attackChance) {  //iykyk
            attack = true;                                       //  <--
        }
        else {
            attack = false;
        }
        return attack;
    }

    void addItemToInventory(item& addedItem) {
        int itemDamageCheck = 0;
        bool weaponCheck = false;
        string yesOrNo1;
        if (addedItem.getItemDamage() > 0) {
            weaponCheck = true;
        }
        if (weaponCheck == true) {
            if (playerInventory.size() == 10) {
                string yesOrNo;
                cout << "You are overencumbered.\n";
                cout << "Do you wish to replace an item?\n";
                cout << "(Choosing \"Yes\" will delete the old item in your inventory)\n";
                cout << ">> ";
                cin >> yesOrNo;
                while (cin.fail() || (yesOrNo != "Yes" && yesOrNo != "yes" && yesOrNo != "No" && yesOrNo != "no")) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input, try again\n";
                    cout << ">> ";
                    cin >> yesOrNo;
                }
                if (yesOrNo == "Yes" || yesOrNo == "yes") {
                    cout << "Which item do you wish to remove?\n";
                    cout << endl;
                    for (int i = 0; i < playerInventory.size(); i++) {
                        cout << i + 1 << ". ";
                        cout << playerInventory[i].getItemName();
                    }
                    int removeChoice2 = 0;
                    cin >> removeChoice2;
                    while (cin.fail() || cin.peek() != '\n' || (removeChoice2 < 1 || removeChoice2 > playerInventory.size())) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid input, try again" << endl;
                        cout << ">> ";
                        cin >> removeChoice2;
                    }
                    playerInventory.erase(playerInventory.begin() + (removeChoice2 - 1));
                }

            }
            for (int i = 0; i < playerInventory.size(); i++) {
                itemDamageCheck = playerInventory[i].getItemDamage();
                if (itemDamageCheck > 0) {
                    break;
                }
            }
            if (itemDamageCheck == 0) {
                playerInventory.push_back(addedItem);
                addedItem.equipNewWeapon(*this);
            }
            else if (itemDamageCheck > 0) {
                cout << "You already are carrying a weapon.\n";
                cout << "Do you wish to replace it?\n";
                cout << "(Choosing \"Yes\" will permanetly delete current weapon)\n";
                cout << "(Type \"yes\" or \"no\")\n";
                cout << ">> ";
                cin >> yesOrNo1;
                while (cin.fail() || (yesOrNo1 != "Yes" && yesOrNo1 != "yes" && yesOrNo1 != "No" && yesOrNo1 != "no")) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input, try again\n";
                    cout << ">> ";
                    cin >> yesOrNo1;
                }
                if (yesOrNo1 == "Yes" || yesOrNo1 == "yes") {
                    int tempItemDamageCheck = 0;
                    for (int i = 0; i < playerInventory.size(); i++) {
                        tempItemDamageCheck = playerInventory[i].getItemDamage();
                        if (tempItemDamageCheck > 0) {
                            playerInventory.erase(playerInventory.begin() + i);
                            break;
                        }
                    }
                    playerInventory.push_back(addedItem);
                    addedItem.equipNewWeapon(*this);
                }
            }
        }
        else if (playerInventory.size() == 10) {
            string yesOrNo2;
            vector<item>tempDisplayInventory;
            for (int i = 0; i < playerInventory.size(); i++) {
                if (playerInventory[i].getItemDamage() == 0) {
                    tempDisplayInventory.push_back(playerInventory[i]);
                }
            }
            cout << "You are overencumbered.\n";
            cout << "Do you wish to replace an item?\n";
            cout << "(Choosing \"Yes\" will delete the old item in your inventory)\n";
            cout << ">> ";
            cin >> yesOrNo2;
            while (cin.fail() || (yesOrNo2 != "Yes" && yesOrNo2 != "yes" && yesOrNo2 != "No" && yesOrNo2 != "no")) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input, try again\n";
                cout << ">> ";
                cin >> yesOrNo2;
            }
            if (yesOrNo2 == "Yes" || yesOrNo2 == "yes") {
                int removeChoice = 0;
                cout << "Choose which item number to remove\n";
                cout << endl;
                for (int i = 0; i < tempDisplayInventory.size(); i++) {
                    cout << i + 1 << ". ";
                    cout << tempDisplayInventory[i].getItemName() << endl;
                }
                cin >> removeChoice;
                while (cin.fail() || cin.peek() != '\n' || (removeChoice < 1 || removeChoice > tempDisplayInventory.size())) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input, try again" << endl;
                    cout << ">> ";
                    cin >> removeChoice;
                }
                string compareItemNames;
                compareItemNames = tempDisplayInventory[removeChoice - 1].getItemName();
                for (int i = 0; i < playerInventory.size(); i++) {
                    if (compareItemNames == playerInventory[i].getItemName()) {
                        playerInventory.erase(playerInventory.begin() + i);
                        playerInventory.push_back(addedItem);
                        break;
                    }
                }
            }
        }
        else {
            playerInventory.push_back(addedItem);
            if (addedItem.getItemDefense() > 0) {
                addedItem.useDefenseItem(*this);
            }
        }
    }
    vector<item>inventoryDisplay;
    void displayUsableInventory() {

        inventoryDisplay.clear();

        for (int i = 0; i < playerInventory.size(); i++) {
            if (playerInventory[i].getItemDamage() == 0 && playerInventory[i].getItemDefense() == 0) {
                inventoryDisplay.push_back(playerInventory[i]);
            }
        }
        for (int i = 0; i < inventoryDisplay.size(); i++) {
            cout << i + 1 << ". ";
            cout << inventoryDisplay[i].getItemName() << endl;
        }
    }

    void removeInventoryItem(string itemName) {
        for (int i = 0; i < playerInventory.size(); i++) {
            if (playerInventory[i].getItemName() == itemName) {
                playerInventory.erase(playerInventory.begin() + i);
                break;
            }
        }
    }
    //=======================================================
};

void item::useHealItem(player& person) {
    int x = person.getMaxHealth();
    int y = getHealAmount();
    int z = person.getCurrentHealth();
    while ((y + z) > x) {
        y--;
    }
    person.modifyCurrentHealthHeal(y);
}

void item::useDefenseItem(player& person) {
    int a = getItemDefense();
    person.modifyPlayerDefense(a);
}

void item::equipNewWeapon(player& person) {
    int a = getItemDamage();
    if (damageCount > 0) {
        person.modifyMaxDamage(damageStorage);
        person.modifyMaxDamage(a);
        damageStorage = damageStorage - damageStorage;
        damageStorage -= a;
    }
    else {
        person.modifyMaxDamage(a);
        damageStorage -= a;
        damageCount++;
        weaponCount++;
    }
}
player scientist;
item scalpel;
item medkit;


/***** Function Prototypes *****/
void mainMenu();
void battleMenu();
void scavengingMenu();

void battleMenuChoices();
void scavengingMenuChoices();

void attackSequence();
void itemInventory();
void scavenging();

void hallwayOption();
void cabinetOption();
void closetOption();

int scientistStats();
int zombieStats(int);

int attackResultSequencing(int);

int range(int, int);    // random number generator

int zombieHealthBar = 100;      // global variable for zombie health bar


string scientistName;   // global variable for scientist name

double scientistLevelOne(double menu_choice) {

    cout << "You are now the rogue scientist. Enter your name: ";
    getline(cin, scientistName);
    cout << endl;
    scientist.birthName(scientistName);
    cout << scientistName << ", you stand before your former lab partner, who is now slowly starting to get up.";
    cout << " You shout his name but all you hear ";
    cout << "is \'Grr, Grr!\'." << endl;
    cout << "His eyes have turned black and he attempts to attack you. You're now realizing what you have created." << endl;
    cout << "You cannot let this escape the lab - it could mean the end of humanity.";
    cout << endl << endl;
    cout << " --- PROJECT[REDACTED] COMMENCING..." << endl;
    //first fight begins.

    cout << "The battle between you and your former lab partner has begun. You have no weapons, ";
    cout << "and all you have are your hands. You must fight for your life!" << endl;

    battleMenu();

    return(0);
}

void attackSequence() {
    int attackResult = range(1, 10);

    attackResultSequencing(attackResult);

}

int attackResultSequencing(int attackResult) {
    int scientistPointsofDamage = 0;
    int zombiePointsofDamage = 0;
    string input_valid;
    int scientistAttack;

    if (attackResult <= 5) {
        cout << endl << "The zombie has attacked you. You now run the risk of turning into a zombie." << endl;
        scientistPointsofDamage = range(1, 30);
        cout << "You have sustained " << scientistPointsofDamage << " points of damage!" << endl;
        scientist.modifyCurrentHealthDamage(scientistPointsofDamage);
        if (scientist.getCurrentHealth() <= 0) {
            cout << "BETTER LUCK NEXT TIME!" << endl;
            cout << "GAME OVER" << endl;
            exit(0);
        }
    }

    else if (attackResult > 5) {
        cout << endl << "You have successfully dodged the zombie attack." << endl;

        if (zombieHealthBar <= 0) {
            cout << "HERO OF HUMANITY!" << endl;
            cout << "VICTORY" << endl;
            exit(0);
        }

        cout << "Press 1 to attack the zombie." << endl;
        cout << ">> ";
        getline(cin, input_valid);
        scientistAttack = num_valid(input_valid, false, false);
        while (scientistAttack != 1) {
            cout << "You must attack the zombie to survive. Press 1 to attack." << endl;
            cout << ">> ";
            getline(cin, input_valid);
            scientistAttack = num_valid(input_valid, false, false);
        }

        zombiePointsofDamage = range(1, 20);
        cout << endl << "The zombie sustained " << zombiePointsofDamage + scientist.getMaxDamage() << " points of damage!" << endl;
        zombieHealthBar -= (zombiePointsofDamage + scientist.getMaxDamage());
    }
    battleMenu();
    return(0);
}

int scientistStats() {
    cout << "You are checking your stats..." << endl;
    scientist.displayStats();
    //add more to this function later
    // health bar, damage sustained.
    // maybe add a recommendation to flee if health is low, or to attack if the zombie is low on health.

    return(0);
}

int zombieStats(int zombieHealthBar) {
    cout << "You are checking the zombie's stats...";
    cout << endl << "Zombie Health Bar: " << zombieHealthBar << endl;
    //add more to this function later
    // health bar, damage sustained.

    return(0);
}


void scavenging() {
    bool cabinet = false;
    bool hallway = false;
    bool closet = false;

    int attackResult = range(1, 4);
    int scientistPointsofDamage = 0;
    string input_valid;
    double options;

    cout << "You are scavenging the area for supplies. The lab is small, and you have to be careful, you never know when the zombie might appear." << endl;
    cout << endl << "You shut the door to the lab firmly behind you, the zombie on the ground, its 'Gr's echoing. Left (1) or Right (2)?" << endl;
    cout << ">> ";
    //left is hallway, right is closet. if you go into the closet, it will provide an option to go into the cabinet. 
    getline(cin, input_valid);
    options = num_valid(input_valid, false, false);

    while (true) {
        if (options == 1) {
            hallwayOption();
            break;
        }
        else if (options == 2) {
            closetOption();
            break;
        }
        else {
            cout << "So you didn't pick an option...I guess you're about to reap the consequences!" << endl;
            if (attackResult <= 5) {
                cout << endl << "\tThe zombie has attacked you." << endl;
                scientistPointsofDamage = range(1, 30);
                cout << "\tYou have sustained " << scientistPointsofDamage << " points of damage!" << endl;
                scientist.modifyCurrentHealthDamage(scientistPointsofDamage);
                if (scientist.getCurrentHealth() <= 0) {
                    cout << "BETTER LUCK NEXT TIME!" << endl;
                    cout << "GAME OVER" << endl;
                    exit(0);
                }
                else {
                    cout << "You have survived the zombie attack. You must continue scavenging to find supplies." << endl;
                    cout << "Left (1) or Right (2)?" << endl;
                    cout << ">> ";
                    getline(cin, input_valid);
                    options = num_valid(input_valid, false, false);
                }
            }
        }
    }

    scavengingMenu();
}

void hallwayOption() {
    //two items will go in here
    cout << "you are in the hallway." << endl;
    

}

void cabinetOption() {
    //two items will go in here
    cout << "you are in the cabinet." << endl;

}

void closetOption() {
    //two items will go in here
    cout << "you are in the closet." << endl;
    cout << "You found a scalpel, and medkit." << endl;
    scientist.addItemToInventory(scalpel);
    scientist.addItemToInventory(medkit);
}

void itemInventory() {
    int yesOrNo = 0;
    cout << "You are checking your items..." << endl;
    cout << endl;
    scientist.displayUsableInventory();
    if (scientist.inventoryDisplay.size() == 0)
    {
        cout << "You have no usable items." << endl;
        return;
    }
    cout << endl;
    cout << "Use Item, 1. Yes, 2. No." << endl;
    cout << ">> ";
    cin >> yesOrNo;
    while (cin.fail() || cin.peek() != '\n' || (yesOrNo != 1 && yesOrNo != 2)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input, try again." << endl;
        cout << ">> ";
        cin >> yesOrNo;
    }
    if (yesOrNo == 1) {
        int healChoice = 0;
        string usedItem;
        cout << "Choose which item to use." << endl;
        scientist.displayUsableInventory();
        cout << endl;
        cout << ">> ";
        cin >> healChoice;
        while (cin.fail() || cin.peek() != '\n' || healChoice < 1 || healChoice > scientist.inventoryDisplay.size()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input, try again." << endl;
            cout << ">> ";
            cin >> healChoice;
        }
        scientist.inventoryDisplay[healChoice - 1].useHealItem(scientist);
        usedItem = scientist.inventoryDisplay[healChoice - 1].getItemName();
        scientist.removeInventoryItem(usedItem);
    }
    else if (yesOrNo == 2) {
        return;
    }
}


// Displays the battle menu, will reprompt unless attack is selected.
void battleMenu() {
    cout << endl << endl;
    cout << "\t\t Battle Menu" << endl;
    cout << "\t\t-------------" << endl;
    cout << "\t\t 1. \tBattle" << endl;
    cout << "\t\t 2. \tItems" << endl;
    cout << "\t\t 3. \t" << scientistName << "'s Stats" << endl;
    cout << "\t\t 4. \tZombie's Stats" << endl;
    cout << "\t\t 5. \tLeave Battle" << endl;

    cout << ">> ";

    battleMenuChoices();
}

void scavengingMenu() {
    cout << endl << endl;
    cout << "\t\t Scavenging Menu" << endl;
    cout << "\t\t-------------" << endl;
    cout << "\t\t 1. \tScavenging" << endl;
    cout << "\t\t 2. \tBattle Menu" << endl;

    cout << ">> ";

    scavengingMenuChoices();
}

void scavengingMenuChoices() {
    string input_valid;
    double scavengingMenu_choice;

    getline(cin, input_valid);
    scavengingMenu_choice = num_valid(input_valid, false, false);

    while (true) {

        // Checks to see if input is valid; short circuit
        if (scavengingMenu_choice == 1) {
            cout << "Make sure to look around, you never know what you might find..." << endl;
            scavenging();
            break;
        }

        if (scavengingMenu_choice == 2) {
            battleMenu();
            break;
        }

        if (scavengingMenu_choice < 1 || scavengingMenu_choice > 2) {
            cout << "Wow... you really can't follow the directions...humanity is at stake (if you care...)." << endl;
            scavengingMenu();
            getline(cin, input_valid);
            scavengingMenu_choice = num_valid(input_valid, false, false);
        }

    }
}

void battleMenuChoices() {
    string input_valid;
    double battleMenu_choice;

    getline(cin, input_valid);
    battleMenu_choice = num_valid(input_valid, false, false);

    while (true) {

        // Checks to see if input is valid; short circuit
        if (battleMenu_choice == 1) {
            attackSequence();
            getline(cin, input_valid);
            battleMenu_choice = num_valid(input_valid, false, false);
            if (battleMenu_choice == 5) {
                cout << "You have left the battle. You are now moving on to level 2." << endl;
            }
            break;
        }

        if (battleMenu_choice == 2) {
            itemInventory();
            battleMenu();
            getline(cin, input_valid);
            battleMenu_choice = num_valid(input_valid, false, false);

        }

        if (battleMenu_choice == 3) {
            cout << "You are checking your stats...";
            scientistStats();

            battleMenu();
            getline(cin, input_valid);
            battleMenu_choice = num_valid(input_valid, false, false);
        }

        if (battleMenu_choice == 4) {
            cout << "You are checking the zombie's stats...";
            zombieStats(zombieHealthBar);
            battleMenu();
            getline(cin, input_valid);
            battleMenu_choice = num_valid(input_valid, false, false);
        }

        if (battleMenu_choice == 5) {
            cout << "You escaped from the zombie. Let's see what you can find around here." << endl;
            cout << endl << "--- PROJECT[REDACTED] COMMENCING...SCAVENGING AND BATTLE" << endl;
            scavengingMenu();
            break;
        }

        if (battleMenu_choice < 1 || battleMenu_choice > 4) {
            cout << "Wow... you really can't follow the directions...humanity is at stake (if you care...)." << endl;
            battleMenu();
            getline(cin, input_valid);
            battleMenu_choice = num_valid(input_valid, false, false);
        }

    }
}

// Displays the zombie option. Unable to play as a zombie, so it will display a message.
// Maybe add a special function, just for fun. 
void zombie() {

    cout << "You found an easter egg!\n";
    cout << "Restart the program to play the game.\n\n";
}


int main() {
    //Items     V V V

    //Items, create item type, set name, set damage/heal/defense	
    // =============================================================

    // Weapons	V V V

    //Scalpel ======================================================
    scalpel.setItemName("Scalpel");
    scalpel.setItemDamage(5);

    //Riot Baton ===================================================
    item baton;
    baton.setItemName("Riot Baton");
    baton.setItemDamage(8);

    //Riot Shield ==================================================
    item shield;
    shield.setItemName("Riot Shield");
    shield.setItemDamage(5);
    shield.setItemDefense(4);

    //Fire Axe =====================================================
    item fireAxe;
    fireAxe.setItemName("Fire Axe");
    fireAxe.setItemDamage(20);

    //Sig M17 ======================================================
    item m17;
    m17.setItemName("Sig Sauer M17");
    m17.setItemDamage(25);

    //M4A1 =========================================================
    item m4;
    m4.setItemName("M4A1");
    m4.setItemDamage(40);

    //Mop ==========================================================
    item mop;
    mop.setItemName("Mop of Doom and Despair"); //ifykyk 😭
    mop.setItemDamage(100);

    // Consumable Heals V V V

    //Brotato Chips ================================================
    item brotatoChips;
    brotatoChips.setItemName("Brotato Chips");
    brotatoChips.setItemHealAmount(10);

    //Chocolate Crunchy Brunch Bar =================================
    item brunchBar;
    brunchBar.setItemName("Chocolate Crunchy Brunch Bar");
    brunchBar.setItemHealAmount(12);

    //Grandpa Smith Apple===========================================
    item apple;
    apple.setItemName("Grandpa Smith Apple");
    apple.setItemHealAmount(8);

    //Red Cow Energy Drink =========================================
    item energyDrink;
    energyDrink.setItemName("Red Cow Energy Drink"); //Does not give you wings
    energyDrink.setItemHealAmount(6);

    //White Bronster Energy Drink===================================
    item whiteEnergy;
    whiteEnergy.setItemName("White Bronster Energy Drink");
    whiteEnergy.setItemHealAmount(67);

    //Bandage ======================================================
    item bandage;
    bandage.setItemName("Bandage");
    bandage.setItemHealAmount(20);

    //Medkit =======================================================
    medkit.setItemName("Medkit");
    medkit.setItemHealAmount(50);

    // Defensive Items V V V

    //Rubber Hazmat Suit ===========================================
    item hazmat;
    hazmat.setItemName("Hazmat Suit");
    hazmat.setItemDefense(2);

    //Site Security ================================================
    item securityVest;
    securityVest.setItemName("Security Vest");
    securityVest.setItemDefense(4);

    //Riot Gear ====================================================
    item rioter;
    rioter.setItemName("Riot Gear");
    rioter.setItemDefense(6);

    //Rapid Response Team Gear =====================================
    item rrt;
    rrt.setItemName("Rapid Response Team Armor");
    rrt.setItemDefense(10);
    //==============================================================================================================
    //==============================================================================================================
    


    // Initialization
    string input_valid;
    double menu_choice;
    

    // Main menu
    mainMenu();

    // Input for menu
    getline(cin, input_valid);
    menu_choice = num_valid(input_valid, false, false);

    // Program
    while (true) {
        // Checks to see if input is valid; short circuit
        if (menu_choice < 1 || menu_choice > 3) {
            cout << "\tFollow the instructions in the menu. Or you might just end up being bitten..." << endl;
            cout << ">> ";
            getline(cin, input_valid);
        }

        // Scientist playthrough
        else if (menu_choice == 1) {
            scientistLevelOne(menu_choice);
            break;
        }

        // Zombie playthrough
        else if (menu_choice == 2) {
            zombie();
            break;
        }

        // Exit
        else {
            break;
        }
    }


    // End of the program
    cout << "Thanks for playing!";

}

// Displays the main menu. Will only pop up at the beginning. 
void mainMenu() {
    cout << "Welcome to Project [REDACTED]. Please select one of the options below: " << endl;
    cout << endl; //Menu Options
    cout << "\t\t Menu" << endl;
    cout << "\t\t-----------" << endl;
    cout << "\t1. \tPlay Scientist" << endl;
    cout << "\t2. \tExit" << endl;

    cout << ">> ";
}

// Generates a random number 
int range(int min, int max) {
    srand(time(NULL)); // Seed the random number generator with the current time
    int x = min + rand() % max;


    return x;
}


double num_valid(string& input_valid, bool negative, bool decimal_bool) {
    while (true) {
        // We're assuming the user is inputting in correctly
        bool is_valid = true;
        int period_count = 0;

        // Checks for no input
        if (input_valid.length() == 0) {
            cout << "Follow the instructions. Or you might just end up being bitten...";
            cout << ">> ";
            getline(cin, input_valid);
            continue;
        }
        else if (input_valid == ".") {
            cout << "Follow the instructions. Or you might just end up being bitten...";
            cout << ">> ";
            getline(cin, input_valid);
            continue;
        }

        // If there is an input, then check every index
        for (int i = 0; i < input_valid.length(); i++) {

            // If the index at i is not a digit
            if (!isdigit(input_valid[i])) {

                // Checks for the amount of decimal periods (if there are in input)
                if (input_valid[i] == '.' && period_count < 1 && decimal_bool) {
                    period_count++;
                    continue;
                }

                // If the integer is a negative, only at i[0] and if interger is longer than 1 index is valid
                // This if statement only enables if negative = true
                else if (input_valid[i] == '-' && input_valid.length() > 1 && i == 0 && negative) {
                    // Then skip this current iteration
                    continue;
                }

                // If it is anything else, the entire input is invalid
                // Immediately break out of the loop and restart the input in the outer loop
                is_valid = false;
                break;
            }
        }

        // Re-prompt the input from user again
        if (is_valid == true) {
            // The input is correct
            break;
        }
        else {
            cout << "Follow the instructions. Or you might just end up being bitten...";
            cout << ">> ";
            getline(cin, input_valid);
        }
    }

    return stod(input_valid);
}
