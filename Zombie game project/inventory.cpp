#include <iostream>
#include <vector>
using namespace std;

int main()
{
    string input;
    
    vector<string> player_inventory;
    vector<string> excess_inventory;
    
    while (true) {
        cout << "1. Insert into player inventory\n";
        cout << "2. Insert into excess inventory\n";
        cout << "3. Check inventories\n";
        cout << "4. Swap items\n";
        cout << ">> ";
        
        getline(cin, input);
        
        if (input == "1") {
            cout << "Insert item into player inventory: ";
            getline(cin, input);
            
            if (player_inventory.size() > 4) {
                excess_inventory.push_back(input);
                cout << input << " is in excess inventory.\n\n";
            }
            else {
                player_inventory.push_back(input);
                cout << input << " is in player inventory.\n\n";
            }
        }
        else if (input == "2") {
            cout << "Insert item into excess inventory: ";
            getline(cin, input);
            excess_inventory.push_back(input);
            cout << input << " is in player inventory.\n\n";
        }
        else if (input == "3") {
            cout << "Player inventory: ";
            
            for (int i = 0; i < player_inventory.size(); i++) {
                cout << player_inventory.at(i) << " ";
            }
            
            cout << endl;
            cout << "Excess inventory: ";
            
            for (int i = 0; i < excess_inventory.size(); i++) {
                cout << excess_inventory.at(i) << " ";
            }
            
            cout << endl << endl;
        }
        else if (input == "4") {
            if (excess_inventory.size() == 0) {
                cout << "There is nothing for you to swap with.\n\n";
            }
            else {
                string a, b;
                int index_a, index_b;
                
                cout << "What from your inventory do you want to swap with?: ";
                getline(cin, a);
                cout << "With?: ";
                getline(cin, b);
                
                for (int i = 0; i < player_inventory.size(); i++) {
                    cout << "loop a\n";
                    
                    if (player_inventory.at(i) == a) {
                        excess_inventory.push_back(player_inventory.at(i));
                        player_inventory.erase(player_inventory.begin() + i);
                        
                        break;
                    }
                }
                
                for (int i = 0; i < excess_inventory.size(); i++) {
                    cout << "loop b\n";
                    
                    if (excess_inventory.at(i) == b) {
                        player_inventory.push_back(excess_inventory.at(i));
                        excess_inventory.erase(excess_inventory.begin() + i);
                        break;
                    }
                }
                
            }
        }
    }

    return 0;
}