#ifndef PLAYER_H
#define PLAYER_H

class player{
private:
	int playerHealth = 30;
	int playerDefense = 0;
	int playerDamage = 5;
	int invSIZE = 2;
public:
	void displayStats() {
		cout << "Player health: " << playerHealth << endl;
		cout << "Player defense: " << playerDefense << endl;
		cout << "Player damage: " << playerDamage << endl;
		cout << "Player inventory: " << invSIZE << endl;

	}
	void modifyHealth(int amount) {
		playerHealth += amount;
	}
	void modifyDefense(int amount) {
		playerDefense += amount;
	}
	void modifyDamage(int amount) {
		playerDamage += amount;
	}

};


#endif
