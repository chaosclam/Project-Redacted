#include <iostream>
#include <cctype>
using namespace std;

// Function prototypes
double num_valid(string & input, bool, bool);

int main()
{
    string input;
    
    getline(cin, input);
    
    cout << num_valid(input, false, false);

    return 0;
}

/************************************************
 * num_valid(string & input, bool, bool)
 * Definition: Input validation for various factors
************************************************/
double num_valid(string & input, bool negative, bool decimal_bool) {
    while (true) {
        // We're assuming the user is inputting in correctly
        bool is_valid = true;
        int period_count = 0;
        
        // Checks for no input
        if (input.length() == 0) {
            cout << "Input must not be empty, try again: ";
            getline(cin, input);
            continue;
        }
        else if (input == ".") {
            cout << "Input must have values and not just a decimal point, try again: ";
            getline(cin, input);
            continue;
        }
	
        // If there is an input, then check every index
        for (int i = 0; i < input.length(); i++) {
            
            // If the index at i is not a digit
            if (!isdigit(input[i])) {
                
                // Checks for the amount of decimal periods (if there are in input)
                if (input[i] == '.' && period_count < 1 && decimal_bool) {
                    period_count++;
                    continue;
                }
                
                // If the integer is a negative, only at i[0] and if interger is longer than 1 index is valid
                // This if statement only enables if negative = true
                else if (input[i] == '-' && input.length() > 1 && i == 0 && negative) {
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
            cout << "Input is invalid, try again: ";
            getline(cin, input);
        }
    }
    
    return stod(input);
}