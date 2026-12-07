
#include <iostream>
using namespace std;

char board[3][3];
int xScore = 0, oScore = 0, draws = 0;

void initialize()
{
    char ch = '1';

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            board[i][j] = ch++;
        }
    }
}

void printBoard()
{
    cout << "\n";

    for(int i = 0; i < 3; i++)
    {
        cout << " ";

        for(int j = 0; j < 3; j++)
        {
            cout << board[i][j];

            if(j < 2)
                cout << " | ";
        }

        cout << endl;

        if(i < 2)
            cout << "---+---+---" << endl;
    }

    cout << endl;
}

bool checkWin(char player)
{
    for(int i = 0; i < 3; i++)
    {
        if(board[i][0] == player &&
           board[i][1] == player &&
           board[i][2] == player)
            return true;

        if(board[0][i] == player &&
           board[1][i] == player &&
           board[2][i] == player)
            return true;
    }

    if(board[0][0] == player &&
       board[1][1] == player &&
       board[2][2] == player)
        return true;

    if(board[0][2] == player &&
       board[1][1] == player &&
       board[2][0] == player)
        return true;

    return false;
}

int main()
{
    char player = 'X';
    int row, col;
    char again;

    do
    {
        initialize();
        player = 'X';

        while(true)
        {
            printBoard();

            cout << "Player " << player << endl;
            cout << "Enter row and column (1-3): ";
            cin >> row >> col;

            if(cin.fail())
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input! Try again.\n";
                continue;
            }

            if(row < 1 || row > 3 ||
               col < 1 || col > 3)
            {
                cout << "Invalid position! Try again.\n";
                continue;
            }

            row--;
            col--;

            if(board[row][col] == 'X' ||
               board[row][col] == 'O')
            {
                cout << "Square already taken! Try again.\n";
                continue;
            }

            board[row][col] = player;

            if(checkWin(player))
            {
                printBoard();
                cout << "Player " << player << " Wins!\n";

                if(player == 'X')
                    xScore++;
                else
                    oScore++;

                break;
            }

            bool full = true;

            for(int i = 0; i < 3; i++)
            {
                for(int j = 0; j < 3; j++)
                {
                    if(board[i][j] != 'X' &&
                       board[i][j] != 'O')
                        full = false;
                }
            }

            if(full)
            {
                printBoard();
                cout << "Game Draw!\n";
                draws++;
                break;
            }

            if(player == 'X')
                player = 'O';
            else
                player = 'X';
        }

        cout << "\nScore Board\n";
        cout << "Player X: " << xScore << endl;
        cout << "Player O: " << oScore << endl;
        cout << "Draws: " << draws << endl;

        cout << "\nPlay again? (Y/N): ";
        cin >> again;

    } while(again == 'Y' || again == 'y');

    cout << "\nThank you for playing!\n";

    return 0;
}
