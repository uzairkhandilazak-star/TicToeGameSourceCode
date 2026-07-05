#include "Game.h"
#include "FileManager.h"

int main()
{
    FileManager::showHistory();

    Game game;
    game.start();

    return 0;
}
