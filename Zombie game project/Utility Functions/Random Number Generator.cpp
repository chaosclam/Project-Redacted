#include <iostream>
#include <cstdlib>
using namespace std;

int range(int, int);

int main()
{
    //***********************************
    // NOTE FOR WHAT YOU NEED: 
    // #include <cstdlib>
    // srand(time(NULL));
    // 
    // int range(int, int); //Function prototype
    // 
    // And the function at the bottom
    //***********************************
    
    //**********************************************************************
    // DOCUMENTATION:
    // The function syntax is int range(int min number, int max number);
    // 
    // For example, range(5, 10); -- Outputs a number between 5 and 10
    //**********************************************************************
    
    return 0;
}

/************************************************
 * num_valid(string & input, bool, bool)
 * Definition: Input validation for various factors
************************************************/
int range(int min, int max) {
    int x = min + rand() % max;
    
    while (true) {
        if (x > max) {
            x = min + rand() % max;
        }
        else {
            break;
        }
    }
    
    return x;
}