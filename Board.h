#ifndef BOARD_H
#define BOARD_H

class Board
{
private:
    // 3x3 array used to store game board data
    char grid[3][3];

public:
    // Constructor
    Board();

    // Displays board in console mode
    void displayBoard();

    // Places X or O on the selected position
    bool placeMark(int row, int col, char mark);

    // Checks if a player has won
    bool checkWinner(char mark);

    // Checks if board is completely filled
    bool isFull();

    // Returns symbol stored in a specific cell
    char getMark(int row, int col);

    // Clears the board and starts a new game
    void resetBoard();
};

#endif
