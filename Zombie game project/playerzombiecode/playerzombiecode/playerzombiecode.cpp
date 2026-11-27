#include <iostream>
#include <limits>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

class player{
private:
	string playerName;
	int maxHealth = 30;
	int currentHealth = 30;
	int playerDefense = 0;
	int playerDamage = 5;
	int invSIZE = 2;
	int soundLevel = 0;
	int attackChance = 5;
public:
	//
	void birthName(string name) {
		playerName = name;
	}
	string getName() {
		return playerName;
	}
	//
	void displayStats() {
		cout << playerName << "'s stats" << endl;
		cout << "Player health: " << currentHealth << "/" << maxHealth << endl;
		cout << "Player defense: " << playerDefense << endl;
		cout << "Player damage: " << playerDamage << endl;
		cout << "Player inventory: " << invSIZE << endl;
	}
	//
	void modifyMaxHealth(int amount) {
		maxHealth += amount;
	}
	int getMaxHealth() {
		return maxHealth;
	}
	void modifyCurrentHealth(int amount) {
		currentHealth += amount;
	}
	int getCurrentHealth() {
		return currentHealth;
	}
	//
	void modifyDefense(int amount) {
		playerDefense += amount;
	}
	int getDefense() {
		return playerDefense;
	}
	//
	void modifyDamage(int amount) {
		playerDamage += amount;
	}
	int getDamage() {
		return playerDamage;
	}
	//
	void modifyInventorySize(int amount) {
		invSIZE += amount;
	}
	int getInvSize() {
		return invSIZE;
	}
	//
	void modifySound(int amount) {
		soundLevel += amount;
		attackChance += soundLevel;

		while (attackChance < 0) {
			attackChance++;
		}
	}
	int getSoundLevel() {
		return soundLevel;
	}
	int getAttackChance() {
		return attackChance;
	}
	//
	bool attackCheck() {
		bool attack = false;
		int samplePaper = rand() % 100 + 1;
		if (samplePaper <= attackChance) {
			attack = true;
		}
		else {
			attack = false;
		}
		return attack;
	}
	//
};

class item {
private:
	string name;
	int healAmount;
	int maxHealth;
	int maxDamage;
	int tempDamage;
	int tempDefense;
	int maxDefense;
public:
	void itemName(string tempName){
		name = tempName;
	}
	//
	void itemHealAmount(int heal) {
		healAmount = heal;
	}
	int getHealAmount() {
		return healAmount;
	}
	//
	void itemMaxH(int maxH) {
		maxHealth = maxH;
	}
	int getItemMaxH() {
		return maxHealth;
	}
	void itemMaxDmg(int maxDmg) {
		maxDamage = maxDmg;
	}
	void itemTempDmg(int tempDmg) {
		tempDamage = tempDmg;
	}
	void itemTempDef(int tempDef) {
		tempDefense = tempDef;
	}
	void itemMaxDef(int maxDef) {
		maxDefense = maxDef;
	}
	void interactHealth(player& person) {
		int x = person.getMaxHealth();
		int y = getHealAmount();
		int z = person.getCurrentHealth();
		while ((y + z) > x) {
			y--;
		}
		person.modifyCurrentHealth(y);
	}
	void interactMaxHealth(player& person) {
		int y = getItemMaxH();
		person.modifyMaxHealth(y);
	}
};
int main() {
	srand(time(NULL));
	player character;
	string playerName;
	cout << "Please enter your name." << endl;
	cout << ">>";
	cin >> playerName;
	while (playerName.length() <= 1) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Name must be greater than 1 character in length. \n";
		cout << "Please re-enter your name\n";
		cout << ">>";
		cin >> playerName;
	}
	character.birthName(playerName);
	character.displayStats();
	return 0;
}