#ifndef ENUM_H
#define ENUM_H

enum class ability_type{ //types of abilities
    damage,
    defense,
    heal,
    self_heal,
    atkup,
    defup
};

enum class item_type { //types of items
    weapon,
    armor,
    add_ability,
    offense_armor,
    defensive_weapon,
    all,
    none //useless item
};

enum class learn_ability {//types of abilities learned by items
    no_ability
};

enum class status { //current status of character
    alive,
    dead,
    left //leaving for a bit
};

enum class Sitem_type { //types of special items
    heal,
    groupheal,
    revive,
    rewind,
    damage,
    atkup,
    defup,

};


#endif