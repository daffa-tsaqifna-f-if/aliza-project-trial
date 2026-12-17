#include <iostream>
#include "start.h"
#include "..\combat.h"
using namespace std;

void welcome(){
    int x;
    while(true){
        cout << "\n";
        cout << "================================\n";
        cout << "             ALIZA\n";
        cout << "================================\n";
        cout << "\n";
        cout << "        1. Start Game\n";
        cout << "        0. Exit\n";
        cout << "\n";
        cout << "================================\n";
        cout << "Choose: ";

        switch (x)
        {
        case 1:
            combat(p, e);
            break;
        
        default:
            break;
        }
    }
}
