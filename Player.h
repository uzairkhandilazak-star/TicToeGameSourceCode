#ifndef PLAYER_H
#define PLAYER_H

#include <string>

using namespace std;

// Base class for all players
class Player
{
protected:

    // Stores player name
    string name;

    // Stores player symbol (X or O)
    char symbol;

public:

    // Constructor initializes name and symbol
    Player(string n, char s);

    // Pure virtual function
    // Must be implemented by derived classes
    virtual void makeMove() = 0;

    // Returns player's name
    string getName();

    // Returns player's symbol
    char getSymbol();

    // Virtual destructor for proper cleanup
    virtual ~Player() {}
};

#endif
