#include <windows.h>
#include "FileManager.h"

// Function that handles window messages
LRESULT CALLBACK WindowProcedure(HWND, UINT, WPARAM, LPARAM);

// 3x3 game board
char board[3][3];

// true = X turn, false = O turn
bool playerX = true;

// Check winner
bool checkWinner(char s)
{
    for(int i = 0; i < 3; i++)
    {
        if(board[i][0] == s &&
           board[i][1] == s &&
           board[i][2] == s)
            return true;

        if(board[0][i] == s &&
           board[1][i] == s &&
           board[2][i] == s)
            return true;
    }

    if(board[0][0] == s &&
       board[1][1] == s &&
       board[2][2] == s)
        return true;

    if(board[0][2] == s &&
       board[1][1] == s &&
       board[2][0] == s)
        return true;

    return false;
}

// Check draw
bool isBoardFull()
{
    for(int r = 0; r < 3; r++)
    {
        for(int c = 0; c < 3; c++)
        {
            if(board[r][c] == ' ')
                return false;
        }
    }

    return true;
}

// Reset game board
void resetGame(HWND hwnd)
{
    playerX = true;

    for(int r = 0; r < 3; r++)
    {
        for(int c = 0; c < 3; c++)
        {
            board[r][c] = ' ';
        }
    }

    for(int i = 100; i <= 108; i++)
    {
        HWND button = GetDlgItem(hwnd, i);

        SetWindowText(button, "");
        EnableWindow(button, TRUE);
    }
}

// Main GUI entry point
int WINAPI WinMain(HINSTANCE hInstance,
                   HINSTANCE,
                   LPSTR,
                   int nCmdShow)
{
    WNDCLASS wc = {};

    wc.lpfnWndProc = WindowProcedure;
wc.hInstance = hInstance;
wc.lpszClassName = "TicTacToeGUI";

// Light blue background
wc.hbrBackground = CreateSolidBrush(RGB(173, 216, 230));

    RegisterClass(&wc);

    HWND hwnd = CreateWindow(
    "TicTacToeGUI",
    "Tic Tac Toe - OOP Project",
    WS_OVERLAPPEDWINDOW,
    CW_USEDEFAULT,
    CW_USEDEFAULT,
    550,
    600,
    NULL,
    NULL,
    hInstance,
    NULL
);

    int id = 100;

    // Create 9 buttons
    for(int r = 0; r < 3; r++)
    {
        for(int c = 0; c < 3; c++)
        {
            board[r][c] = ' ';

            CreateWindow(
                "BUTTON",
                "",
                WS_VISIBLE | WS_CHILD,
                50 + c * 100,
                50 + r * 100,
                90,
                90,
                hwnd,
                (HMENU)id++,
                hInstance,
                NULL
            );
        }
    }

    ShowWindow(hwnd, nCmdShow);

    MSG msg;

    while(GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return msg.wParam;
}

// Handle button clicks
LRESULT CALLBACK WindowProcedure(HWND hwnd,
                                 UINT msg,
                                 WPARAM wParam,
                                 LPARAM lParam)
{
    switch(msg)
    {
        case WM_COMMAND:
        {
            int id = LOWORD(wParam);

            if(id >= 100 && id <= 108)
            {
                int index = id - 100;

                int row = index / 3;
                int col = index % 3;

                HWND button = (HWND)lParam;

                char symbol = playerX ? 'X' : 'O';

                board[row][col] = symbol;

                char text[2] = {symbol, '\0'};

                SetWindowText(button, text);

                EnableWindow(button, FALSE);

                // Winner check
                if(checkWinner(symbol))
                {
                    char msgText[50];

                    wsprintf(msgText,
                             "Player %c Wins!",
                             symbol);

                    // Save winner to scores.txt
                    if(symbol == 'X')
                        FileManager::saveWinner("Player X");
                    else
                        FileManager::saveWinner("Player O");

                    MessageBox(
                        hwnd,
                        msgText,
                        "Winner",
                        MB_OK
                    );

                    resetGame(hwnd);

                    return 0;
                }

                // Draw check
                if(isBoardFull())
                {
                    MessageBox(
                        hwnd,
                        "Match Draw!",
                        "Draw",
                        MB_OK
                    );

                    resetGame(hwnd);

                    return 0;
                }

                // Change turn
                playerX = !playerX;
            }

            break;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProc(hwnd,
                                 msg,
                                 wParam,
                                 lParam);
    }

    return 0;
}
