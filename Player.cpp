#include "Player.h"

// Constructor initializes player name and symbol
Player::Player(string n, char s)
{
    name = n;
    symbol = s;
}

// Returns the player's name
string Player::getName()
{
    return name;
}

// Returns the player's symbol (X or O)
char Player::getSymbol()
{
    return symbol;
}
