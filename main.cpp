#include "game.h"

int main()
{
    game game;
    while(game.running()) {
        game.update();
        game.render();
    }
}
