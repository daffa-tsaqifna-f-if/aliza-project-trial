#ifndef PLAYER_H
#define PLAYER_H
#include "chara.h"
using namespace std;


struct inventory{
    special_items* items;
    items_list* equipments;
};

struct player{
    party* party;
    inventory* inventory;
};





#endif