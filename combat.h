#ifndef COMBAT_H
#define COMBAT_H

#include "chara create/player.h"
#include "chara create/enemy.h"

// Snapshot of combat state
struct combat_snapshot {
    int aliza_hp;
    int enemy_hp;

    status aliza_status;
    status enemy_status;
};

// Stack ADT
struct stack_node {
    combat_snapshot info;
    stack_node* next;
};

struct combat_stack {
    stack_node* top;
};

// Stack operations
void push(combat_stack &s, combat_snapshot data);
combat_snapshot pop(combat_stack &s);
bool isEmpty(const combat_stack &s);
void clearStack(combat_stack &s);

// Combat
void combat(player &p, Enemy &e);

#endif  