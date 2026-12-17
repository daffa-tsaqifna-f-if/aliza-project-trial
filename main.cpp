#include "menu/start.h"
#include "func.h"
#include "combat.h"
using namespace std;
int main(){
    player p;
    Enemy e;

    newplayer(p);
    newenemy(e);

    welcome(p, e);


}