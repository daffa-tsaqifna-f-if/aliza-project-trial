#ifndef PLAYER_H
#define PLAYER_H
#include "chara.h"
using namespace std;


#pragma region player //player stuffs

struct inventory{
    special_items* items;
    items_list* equipments;
};

struct player{
    party* party;
    inventory* inventory;
};

#pragma endregion


#endif