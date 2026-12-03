#include "combat.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <limits>

using namespace std;

// Dota-style armor calculation
int calculate_damage(int raw_damage, int target_def) {
    float reduction = (0.06f * target_def) /
                     (1.0f + 0.06f * abs(target_def));

    float final_damage = raw_damage * (1.0f - reduction);

    return max(1, (int)round(final_damage));
}

// Restore HP without exceeding maximum HP
int restore_hp(character &target, int amount) {
    int old_hp = target.stats.current.hp;

    target.stats.current.hp = min(
        target.stats.max.hp,
        target.stats.current.hp + amount
    );

    return target.stats.current.hp - old_hp;
}

void combat(player &p, Enemy &e) {

    if (p.party == nullptr || p.party->first == nullptr ||
        e.enemy == nullptr || e.enemy->first == nullptr) {
        cout << "Combat cannot start. Missing character data.\n";
        return;
    }

    character &aliza = p.party->first->info;
    character &enemy = e.enemy->first->info;

    cout << "\n========== COMBAT ==========\n";
    cout << aliza.nama << " VS " << enemy.nama << "\n";

    while (aliza.stats.current.hp > 0 &&
           enemy.stats.current.hp > 0) {

        // PLAYER TURN
        cout << "\n========== PLAYER TURN ==========\n";

        cout << aliza.nama << " HP: "
             << aliza.stats.current.hp << "/"
             << aliza.stats.max.hp << "\n";

        cout << enemy.nama << " HP: "
             << enemy.stats.current.hp << "/"
             << enemy.stats.max.hp << "\n";

        cout << "\nAbilities:\n";

        // Display ability linked list
        ability_node* current = aliza.abilities.first;
        int count = 1;

        while (current != nullptr) {
            cout << count << ". " << current->info.name
                 << " - " << current->info.desc << "\n";

            current = current->next;
            count++;
        }

        cout << "0. Flee\n";
        cout << "Choose: ";

        int choice;

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            continue;
        }

        if (choice == 0) {
            cout << "\n" << aliza.nama << " escaped!\n";
            return;
        }

        // Find selected ability
        ability_node* selected = aliza.abilities.first;

        for (int i = 1; i < choice && selected != nullptr; i++) {
            selected = selected->next;
        }

        if (selected == nullptr) {
            cout << "Invalid ability choice!\n";
            continue;
        }

        ability_info &ability = selected->info;

        cout << "\n" << aliza.nama
             << " uses " << ability.name << "!\n";

        // Execute ability based on type
        switch (ability.type) {

            case ability_type::damage: {
                int damage = calculate_damage(
                    ability.value1,
                    enemy.stats.current.def
                );

                enemy.stats.current.hp -= damage;

                if (enemy.stats.current.hp < 0)
                    enemy.stats.current.hp = 0;

                cout << "Dealt " << damage << " damage!\n";
                break;
            }

            case ability_type::heal:
            case ability_type::self_heal: {
                int healed = restore_hp(aliza, ability.value1);

                cout << "Recovered " << healed << " HP!\n";
                break;
            }

            default:
                cout << "This ability type is not implemented yet!\n";
                continue;
        }

        // CHECK ENEMY DEATH
        if (enemy.stats.current.hp <= 0) {
            enemy.status = status::dead;
            cout << "\n" << enemy.nama << " was defeated!\n";
            break;
        }

        // ENEMY TURN
        cout << "\n========== ENEMY TURN ==========\n";

        ability_node* enemy_ability = enemy.abilities.first;

        if (enemy_ability == nullptr) {
            cout << enemy.nama << " has no abilities!\n";
            continue;
        }

        if (enemy_ability->info.type == ability_type::damage) {

            int damage = calculate_damage(
                enemy_ability->info.value1,
                aliza.stats.current.def
            );

            aliza.stats.current.hp -= damage;

            if (aliza.stats.current.hp < 0)
                aliza.stats.current.hp = 0;

            cout << enemy.nama << " uses "
                 << enemy_ability->info.name << "!\n";

            cout << "Dealt " << damage << " damage!\n";
        }

        // CHECK PLAYER DEATH
        if (aliza.stats.current.hp <= 0) {
            aliza.status = status::dead;
            cout << "\n" << aliza.nama << " was defeated!\n";
            break;
        }
    }

    cout << "\n========== COMBAT END ==========\n";
    cout << aliza.nama << " HP: "
         << aliza.stats.current.hp << "\n";

    cout << enemy.nama << " HP: "
         << enemy.stats.current.hp << "\n";
}