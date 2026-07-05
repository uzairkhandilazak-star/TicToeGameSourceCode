#include "Board.h"
#include <iostream>

using namespace std;

// Constructor calls resetBoard() to create an empty board
Board::Board()
{
    resetBoard();
}

// This function clears the board by filling all cells with spaces
void Board::resetBoard()
{
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            grid[i][j] = ' ';
        }
    }
}

// This function displays the board in console mode
void Board::displayBoard()
{
    cout << endl;

    for(int i = 0; i < 3; i++)
    {
        cout << " ";

        for(int j = 0; j < 3; j++)
        {
            cout << grid[i][j];

            // Print separator between columns
            if(j < 2)
                cout << " | ";
        }

        cout << endl;

        // Print separator between rows
        if(i < 2)
            cout << "---|---|---" << endl;
    }

    cout << endl;
}

// Places X or O on the selected cell
bool Board::placeMark(int row, int col, char mark)
{
    // Check if the cell is empty
    if(grid[row][col] == ' ')
    {
        grid[row][col] = mark;
        return true;
    }

    // Return false if cell is already occupied
    return false;
}

// Checks if a player has won the game
bool Board::checkWinner(char mark)
{
    // Check all rows
    for(int i = 0; i < 3; i++)
    {
        if(grid[i][0] == mark &&
           grid[i][1] == mark &&
           grid[i][2] == mark)
            return true;
    }

    // Check all columns
    for(int i = 0; i < 3; i++)
    {
        if(grid[0][i] == mark &&
           grid[1][i] == mark &&
           grid[2][i] == mark)
            return true;
    }

    // Check main diagonal
    if(grid[0][0] == mark &&
       grid[1][1] == mark &&
       grid[2][2] == mark)
        return true;

    // Check other diagonal
    if(grid[0][2] == mark &&
       grid[1][1] == mark &&
       grid[2][0] == mark)
        return true;

    // No winning condition found
    return false;
}

// Checks if all cells are filled
bool Board::isFull()
{
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            // If an empty cell exists, board is not full
            if(grid[i][j] == ' ')
                return false;
        }
    }

    // All cells are occupied
    return true;
}

// Returns the symbol stored in a specific cell
char Board::getMark(int row, int col)
{
    return grid[row][col];
}
