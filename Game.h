#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "HumanPlayer.h"

// This class controls the complete game
class Game
{
private:

    // Game board object
    Board board;

    // Two player objects
    HumanPlayer player1;
    HumanPlayer player2;

public:

    // Constructor
    Game();

    // Starts and manages the game
    void start();
};

#endif
