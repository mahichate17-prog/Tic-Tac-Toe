
#include <iostream>
using namespace std;

// DISPLAY GAME BOARD
void displayBoard(char board[3][3])
{
    cout << "\n";

    for (int i = 0; i < 3; i++)
    {
        cout << " ";

        for (int j = 0; j < 3; j++)
        {
            cout << board[i][j];

            if (j < 2)
                cout << " | ";
        }

        cout << endl;

        if (i < 2)
            cout << "---+---+---\n";
    }

    cout << endl;
}

// CHECK WINNING CONDITION
bool checkWin(char board[3][3], char player)
{
    // Check rows and columns
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == player &&
            board[i][1] == player &&
            board[i][2] == player)
            return true;

        if (board[0][i] == player &&
            board[1][i] == player &&
            board[2][i] == player)
            return true;
    }

    // Check diagonals
    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player)
        return true;

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player)
        return true;

    return false;
}

// CHECK DRAW CONDITION
bool checkDraw(char board[3][3])
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == ' ')
                return false;
        }
    }

    return true;
}

// PLAY GAME
void playGame()
{
    char board[3][3] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}
    };

    char player = 'X';
    int position;
    int row, col;

    cout << "\n===== TIC TAC TOE =====\n";
    cout << "Player 1: X\n";
    cout << "Player 2: O\n";

    while (true)
    {
        displayBoard(board);

        cout << "Player " << player;
        cout << ", enter position (1-9): ";

        cin >> position;

        // Validate input
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\nInvalid input! Enter a number.\n";
            continue;
        }

        if (position < 1 || position > 9)
        {
            cout << "\nInvalid position! Choose 1-9.\n";
            continue;
        }

        // Convert position into row and column
        row = (position - 1) / 3;
        col = (position - 1) % 3;

        // Check whether position is occupied
        if (board[row][col] != ' ')
        {
            cout << "\nPosition already occupied! Try again.\n";
            continue;
        }

        // Place player's symbol
        board[row][col] = player;

        // Check winner
        if (checkWin(board, player))
        {
            displayBoard(board);
            cout << "\nPlayer " << player << " WINS!\n";
            break;
        }

        // Check draw
        if (checkDraw(board))
        {
            displayBoard(board);
            cout << "\nGAME DRAW!\n";
            break;
        }

        // Switch player
        if (player == 'X')
            player = 'O';
        else
            player = 'X';
    }
}

// MAIN FUNCTION
int main()
{
    char replay;

    do
    {
        playGame();

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> replay;

    } while (replay == 'Y' || replay == 'y');

    cout << "\nThank you for playing!\n";

    return 0;
}
