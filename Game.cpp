#include "Game.h"
#include <iostream>
#include "FileManager.h"
#include <stdexcept>

using namespace std;

// Constructor initializes two players with names and symbols
Game::Game()
    : player1("Player 1", 'X'),
      player2("Player 2", 'O')
{
}

// Main game loop
void Game::start()
{
    int row, col;

    // Player 1 starts first
    HumanPlayer* currentPlayer = &player1;

    while(true)
    {
        // Display current board
        board.displayBoard();

        // Ask current player for move
        cout << currentPlayer->getName()
             << " (" << currentPlayer->getSymbol()
             << ") Enter row and column (0-2): ";

        cin >> row >> col;

        try
        {
            // Check if entered position is valid
            if(row < 0 || row > 2 || col < 0 || col > 2)
            {
                throw runtime_error("Row and Column must be between 0 and 2");
            }
        }
        catch(exception& e)
        {
            cout << e.what() << endl;
            continue;
        }

        // Try to place X or O on board
        if(!board.placeMark(row, col, currentPlayer->getSymbol()))
        {
            cout << "Invalid move! Try again.\n";
            continue;
        }

        // Check if current player wins
        if(board.checkWinner(currentPlayer->getSymbol()))
        {
            board.displayBoard();

            cout << currentPlayer->getName()
                 << " Wins!\n";

            // Save winner in scores.txt
            FileManager::saveWinner(currentPlayer->getName());

            break;
        }

        // Check for draw condition
        if(board.isFull())
        {
            board.displayBoard();

            cout << "Match Draw!\n";

            break;
        }

        // Switch player turn
        if(currentPlayer == &player1)
            currentPlayer = &player2;
        else
            currentPlayer = &player1;
    }
}
