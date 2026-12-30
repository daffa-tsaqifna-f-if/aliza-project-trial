#include "story1.h"
#include "../dialogs/sfx.h"
#include "../dialogs/dialogue.h"

namespace {
    const Speaker E = {"ELIZA"};
}

void story_1() {

    setTextSpeed(120);
    setTypingSfx(true);
    //intro
    narrate("...",aliza_text::TextEffect::ContinuousGlitch);
    narrate("Outsider",aliza_text::TextEffect::ContinuousGlitch);
    narrate("I have always been",aliza_text::TextEffect::ContinuousGlitch);
    narrate("an outsider",aliza_text::TextEffect::ContinuousGlitch);
    narrate("which world do I really belong to?",aliza_text::TextEffect::ContinuousGlitch);
    narrate("...",aliza_text::TextEffect::ContinuousGlitch);

    setTextSpeed(85);
    setScene("Eliza's room ");

    narrate("Eliza was reading a book");
    narrate("the alice in wonderland book");

    say(E,"this…");
    say(E,"This book is amazing!!!");
    say(E,"Alice in wonderland, I love it so much! I wanna explore wonderland too!");
    say(E,"this reminds me, I saw a strange lady with a strange scents and clothes yesterday");
    say(E,"she told me that my imagination is the most powerful things to ever exist");
    say(E,"I’ll just, hmmmm");
    say(E,"...");

    setScene("Eliza's room ", aliza_text::TextEffect::Rainbow);
    say(E,"there we go");
    say(E,"now the world looks a bit more wonderful!");
    say(E,"let’s go go go! Explore! And maybe I’ll meet Alice or even the Queen Of Hearts.");
    say(E,"but... maybe i'll explore my new room first hehe");
    quest_1();
    say(E,"wha?");



    setTypingSfx(false);
    system("cls");
}

void quest_1(){
1. 
    Eliza: Alice in wonderland, my favorite storybook!
    Eliza: it’ll be nice if I got to live in wonderland, not this humid tropical country…

2. 
    Eliza: my bed, it’s so comfy to lie down here

3. 
    Eliza: ughhh, I hate doing homeworks, too much thinking

4. 
    Eliza: why can’t the flowers in my room talk?
    
5.  before touching everything else
    Eliza: its not time for me to explore yet

6. Touch door after touching everything else
    Eliza: into the rabbit hole we go!!

while (true){
    int answer = choice({
    "Touch book",
    "Touch bed",
    "Touch table",
    "Touch illusion flower",
    "Touch door",
});

    if (answer == 0) {
    say(E, "Well then, hop we go!");
}
else if (answer == 1) {
    say(E, "Don't scare me, young lady!");
}
else {
    say(E, "...");
}



}


    


}