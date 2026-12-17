#ifndef PLAYER_H
#define PLAYER_H
#include "chara.h"
#include "enemy.h"
using namespace std;


struct inventory{
    special_items* items;
    items_list* equipments;
};

struct player{
    party* party;
    inventory* inventory;
};

struct Enemy{
    party* enemy;
    loots* loot;
};




#endif