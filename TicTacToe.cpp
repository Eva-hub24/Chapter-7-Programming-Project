// tictactoe.cpp
// A two-player tic-tac-toe game using a 3x3 char array as the board.

#include <iostream>
using namespace std;

const int SIZE = 3;
enum BoardState { PLAY, TIE, X_WIN, O_WIN };
enum CheckState { SPACE_LEFT, NO_SPACE, WINNER };

// Function Prototypes
void initializeBoard(char board[][SIZE]);
void displayBoard(const char board[][SIZE]);
void getLocation(int &row, int &col, const char board[][SIZE]);
void placeToken(char token, char board[][SIZE]);
CheckState checkForWinner(char token, const char board[][SIZE]);
BoardState getBoardState(char token, const char board[][SIZE]);

int main()
{
    char board[SIZE][SIZE];
    const char PLAYER1_TOKEN = 'X';
    const char PLAYER2_TOKEN = 'O';
    BoardState state = PLAY;

    initializeBoard(board);
    displayBoard(board);

    while (state == PLAY)
    {
        placeToken(PLAYER1_TOKEN, board);
        displayBoard(board);
        state = getBoardState(PLAYER1_TOKEN, board);

        if (state == PLAY)
        {
            placeToken(PLAYER2_TOKEN, board);
            displayBoard(board);
            state = getBoardState(PLAYER2_TOKEN, board);
        }
    }

    if (state == X_WIN)
        cout << "Player 1 (X) wins!\n";
    else if (state == O_WIN)
        cout << "Player 2 (O) wins!\n";
    else
        cout << "The game is a tie!\n";

    return 0;
}

//******************************************************************
// initializeBoard assigns '*' to every location in the board array.*
//******************************************************************
void initializeBoard(char board[][SIZE])
{
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            board[r][c] = '*';
}

//******************************************************************
// displayBoard shows row/column numbers and the current contents   *
// of the board array.                                              *
//******************************************************************
void displayBoard(const char board[][SIZE])
{
    cout << "\n    1   2   3\n";
    for (int r = 0; r < SIZE; r++)
    {
        cout << "  " << r + 1 << " ";
        for (int c = 0; c < SIZE; c++)
        {
            cout << board[r][c];
            if (c < SIZE - 1) cout << " | ";
        }
        cout << endl;
    }
}

//******************************************************************
// getLocation prompts for a row and column (1-3), validates the    *
// index range, and verifies the cell is available ('*'), repeating *
// until a valid, open location is entered.                         *
//******************************************************************
void getLocation(int &row, int &col, const char board[][SIZE])
{
    bool valid = false;

    while (!valid)
    {
        cout << "Enter row (1-3): ";
        cin >> row;
        cout << "Enter column (1-3): ";
        cin >> col;

        if (row < 1 || row > 3 || col < 1 || col > 3)
        {
            cout << "Row and column must be between 1 and 3. Try again.\n";
        }
        else if (board[row - 1][col - 1] != '*')
        {
            cout << "That location is already taken. Try again.\n";
        }
        else
        {
            valid = true;
        }
    }

    row = row - 1; // convert to 0-based index
    col = col - 1;
}

//******************************************************************
// placeToken gets a valid location from getLocation and assigns    *
// the token to that board location.                                *
//******************************************************************
void placeToken(char token, char board[][SIZE])
{
    int row, col;
    string player = (token == 'X') ? "Player 1" : "Player 2";
    cout << "\n" << player << " (" << token << "), select your location.\n";
    getLocation(row, col, board);
    board[row][col] = token;
}

//******************************************************************
// checkForWinner checks all rows, columns, and diagonals for three *
// matching tokens. If none found, checks for remaining empty cells.*
//******************************************************************
CheckState checkForWinner(char token, const char board[][SIZE])
{
    // Check rows and columns
    for (int i = 0; i < SIZE; i++)
    {
        if (board[i][0] == token && board[i][1] == token && board[i][2] == token)
            return WINNER;
        if (board[0][i] == token && board[1][i] == token && board[2][i] == token)
            return WINNER;
    }

    // Check diagonals
    if (board[0][0] == token && board[1][1] == token && board[2][2] == token)
        return WINNER;
    if (board[0][2] == token && board[1][1] == token && board[2][0] == token)
        return WINNER;

    // Check for remaining space
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            if (board[r][c] == '*')
                return SPACE_LEFT;

    return NO_SPACE;
}

//******************************************************************
// getBoardState calls checkForWinner and translates the result     *
// into a BoardState, choosing X_WIN or O_WIN based on the token.   *
//******************************************************************
BoardState getBoardState(char token, const char board[][SIZE])
{
    CheckState result = checkForWinner(token, board);

    if (result == WINNER)
        return (token == 'X') ? X_WIN : O_WIN;
    else if (result == NO_SPACE)
        return TIE;
    else
        return PLAY;
}
