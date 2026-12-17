#ifndef ENEMY_H
#define ENEMY_H

#include "chara.h"

struct loots {
    items_list* items;
};

struct Enemy_master_list {
    party* enemy;
};

struct Enemy {
    party* enemy;
    loots* loot;
};

#endif