#include <iostream>
#include "func.h"
#include "combat.h"
using namespace std;
int main(){
    player p;
    Enemy e;

    newplayer(p);
    newenemy(e);

    printing(p);

    combat(p, e);



}