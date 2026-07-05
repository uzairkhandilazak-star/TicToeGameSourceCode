#ifndef HUMANPLAYER_H
#define HUMANPLAYER_H

#include "Player.h"

// HumanPlayer class inherits from Player class
class HumanPlayer : public Player
{
public:

    // Constructor initializes player name and symbol
    HumanPlayer(string n, char s);

    // Function for player's move
    void makeMove() override;
};

#endif
