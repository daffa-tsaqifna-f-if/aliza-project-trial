#include <iostream>
#include <thread>
#include <chrono>
#include "start.h"
#include "../combat.h"
using namespace std;

void welcome(player &p, Enemy &e){

 int choice;

while (true) {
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
    cin >> choice;

    switch (choice) {
        case 1:
            cout << "\nStarting game...\n";
            this_thread::sleep_for(chrono::seconds(1));
            system("cls");
            combat(p, e);
            return;

        case 0:
            cout << "\nGoodbye!\n";
            return;

        default:
            cout << "\nInvalid choice. Try again.\n";
            break;
        }
    }
}
