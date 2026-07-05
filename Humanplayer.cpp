#include "HumanPlayer.h"
#include <iostream>

using namespace std;

// Constructor passes player name and symbol to Player class
HumanPlayer::HumanPlayer(string n, char s)
    : Player(n, s)
{
}

// Displays player's turn message
void HumanPlayer::makeMove()
{
    cout << name << "'s turn" << endl;
}
