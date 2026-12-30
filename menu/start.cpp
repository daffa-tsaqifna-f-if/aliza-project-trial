#include <iostream>
#include <thread>
#include <chrono>
#include "start.h"
#include "../combat.h"
#include "../story-1/story1.h"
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
        cout << "        2. combat testing\n";
        cout << "        0. Exit\n";
        cout << "\n";
        cout << "================================\n";
        cout << "Choose: \n";
        cin >> choice;

        switch (choice) {
            case 1:
                system("cls");
                story_1();
                break;
            case 2:
                cout << "Starting game...\n";
                this_thread::sleep_for(chrono::seconds(1));
                system("cls");
                combat(p, e);
                system("cls");
                break;
            case 0:
                system("cls");
                cout << "Goodbye!\n";
                return;
            default:
                cout << "Invalid choice. Try again.\n";
                break;
            }
        }
}
