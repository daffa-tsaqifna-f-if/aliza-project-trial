#include "combat.h"
#include "dialogs/combat_renderer.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <limits>

using namespace std;

// ==================== STACK ADT ====================

bool isEmpty(const combat_stack &s) {
    return s.top == nullptr;
}

void push(combat_stack &s, combat_snapshot data) {
    stack_node* newNode = new stack_node;

    newNode->info = data;
    newNode->next = s.top;

    s.top = newNode;
}

combat_snapshot pop(combat_stack &s) {
    if (isEmpty(s)) {
        return {};
    }

    stack_node* temp = s.top;
    combat_snapshot data = temp->info;

    s.top = s.top->next;
    delete temp;

    return data;
}

void clearStack(combat_stack &s) {
    while (!isEmpty(s)) {
        pop(s);
    }
}

// ==================== DAMAGE CALCULATION ====================

int calculate_damage(int raw_damage, int target_def) {
    float reduction = (0.06f * target_def) /
                      (1.0f + 0.06f * abs(target_def));

    float final_damage = raw_damage * (1.0f - reduction);

    cout << "Damage Reduction: " << reduction * 100 << "%\n";

    return max(1, (int)round(final_damage));
}

// ==================== HEALING ====================

int restore_hp(character &target, int amount) {
    int old_hp = target.stats.current.hp;

    target.stats.current.hp = min(
        target.stats.max.hp,
        target.stats.current.hp + amount
    );

    return target.stats.current.hp - old_hp;
}

// ==================== COMBAT ====================

void combat(player &p, Enemy &e) {

    if (p.party == nullptr || p.party->first == nullptr ||
        e.enemy == nullptr || e.enemy->first == nullptr) {

        cout << "Combat cannot start. Missing character data.\n";
        return;
    }

    character &aliza = p.party->first->info;
    character &enemy = e.enemy->first->info;

    combat_stack history;
    history.top = nullptr;

    cout << "\n========== COMBAT ==========\n";
    cout << aliza.nama << " VS " << enemy.nama << "\n";

    while (aliza.stats.current.hp > 0 &&
           enemy.stats.current.hp > 0) {

        // Save state before this round
        combat_snapshot before_round = {
            aliza.stats.current.hp,
            enemy.stats.current.hp,
            aliza.status,
            enemy.status
        };

        // ==================== PLAYER TURN ====================

        cout << "\n========== PLAYER TURN ==========\n";

        cout << aliza.nama << " HP: "
             << aliza.stats.current.hp << "/"
             << aliza.stats.max.hp << "\n";

        cout << enemy.nama << " HP: "
             << enemy.stats.current.hp << "/"
             << enemy.stats.max.hp << "\n";

        cout << "\nAbilities:\n";

        ability_node* current = aliza.abilities.first;
        int count = 1;

        while (current != nullptr) {
            cout << count << ". " << current->info.name
                 << " - " << current->info.desc << "\n";

            current = current->next;
            count++;
        }

        cout << "0. Flee\n";
        cout << "-1. Rewind Time\n";
        cout << "Choose: ";

        int choice;

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            continue;
        }

        // ==================== FLEE ====================

        if (choice == 0) {
            cout << "\n" << aliza.nama << " escaped!\n";
            clearStack(history);
            return;
        }

        // ==================== REWIND ====================

        if (choice == -1) {

            if (isEmpty(history)) {
                cout << "\nNo previous timeline available!\n";
                continue;
            }

            combat_snapshot previous = pop(history);

            aliza.stats.current.hp = previous.aliza_hp;
            enemy.stats.current.hp = previous.enemy_hp;

            aliza.status = previous.aliza_status;
            enemy.status = previous.enemy_status;

            cout << "\n========== TIME REWIND ==========\n";
            cout << "Time has been reversed!\n";

            cout << aliza.nama << " HP: "
                 << aliza.stats.current.hp << "\n";

            cout << enemy.nama << " HP: "
                 << enemy.stats.current.hp << "\n";

            continue;
        }

        // ==================== SELECT ABILITY ====================

        ability_node* selected = aliza.abilities.first;

        for (int i = 1; i < choice && selected != nullptr; i++) {
            selected = selected->next;
        }

        if (selected == nullptr || choice < 1) {
            cout << "Invalid ability choice!\n";
            continue;
        }

        ability_info &ability = selected->info;

        cout << "\n" << aliza.nama
             << " uses " << ability.name << "!\n";

        // ==================== EXECUTE ABILITY ====================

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

        // ==================== CHECK ENEMY DEATH ====================

        if (enemy.stats.current.hp <= 0) {
            enemy.status = status::dead;
            cout << "\n" << enemy.nama << " was defeated!\n";
            break;
        }

        // ==================== ENEMY TURN ====================

        cout << "\n========== ENEMY TURN ==========\n";

        ability_node* enemy_ability = enemy.abilities.first;

        if (enemy_ability == nullptr) {
            cout << enemy.nama << " has no abilities!\n";

            // Save this completed round
            push(history, before_round);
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

        // ==================== CHECK PLAYER DEATH ====================

        if (aliza.stats.current.hp <= 0) {
            aliza.status = status::dead;
            cout << "\n" << aliza.nama << " was defeated!\n";
            break;
        }

        // Save completed round into history
        push(history, before_round);
    }

    // ==================== COMBAT END ====================

    cout << "\n========== COMBAT END ==========\n";

    cout << aliza.nama << " HP: "
         << aliza.stats.current.hp << "\n";

    cout << enemy.nama << " HP: "
         << enemy.stats.current.hp << "\n";

    clearStack(history);
}