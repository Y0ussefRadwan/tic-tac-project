#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <cstdlib>
#include <limits>

using namespace std;

// Global variables
string  player1, player2;
char sym1, sym2;
char currentPlayer;

char board[3][3] = {
    {'1','2','3'},
    {'4','5','6'},
    {'7','8','9'}
};

////////////////////////////////////////////////
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

////////////////////////////////////////////////
void Start() {
    cout << "Enter Your Name player (1): ";
    getline(cin, player1);

    cout << "Enter Your Name player (2): ";
    getline(cin, player2);
}

////////////////////////////////////////////////
void symbol() {
    cout << player1 << " choose your symbol (X or O): ";
    cin >> sym1;
    sym1 = toupper(sym1);

    while (sym1 != 'X' && sym1 != 'O') {
        cout << "Invalid choice! Choose X or O: ";
        cin >> sym1;
        sym1 = toupper(sym1);
    }

    sym2 = (sym1 == 'X') ? 'O' : 'X';
    currentPlayer = sym1;

    cout << player1 << " is: " << sym1 << endl;
    cout << player2 << " is: " << sym2 << endl;
//clear
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

////////////////////////////////////////////////
void displayBoard() {
    cout << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        cout << endl;
        if (i < 2) cout << "--|---|--" << endl;
    }
}

////////////////////////////////////////////////
bool makeMove() {
    int choice;
    cout << "\nPlayer (" << currentPlayer << ") choose position: ";
    cin >> choice;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }

    if (choice < 1 || choice > 9)
        return false;

    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    if (board[row][col] == 'X' || board[row][col] == 'O')
        return false;

    board[row][col] = currentPlayer;
    return true;
}

////////////////////////////////////////////////
void switchPlayer() {
    currentPlayer = (currentPlayer == sym1) ? sym2 : sym1;
}

////////////////////////////////////////////////
bool checkWin() {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == currentPlayer &&
            board[i][1] == currentPlayer &&
            board[i][2] == currentPlayer)
            return true;

        if (board[0][i] == currentPlayer &&
            board[1][i] == currentPlayer &&
            board[2][i] == currentPlayer)
            return true;
    }

    if (board[0][0] == currentPlayer &&
        board[1][1] == currentPlayer &&
        board[2][2] == currentPlayer)
        return true;

    if (board[0][2] == currentPlayer &&
        board[1][1] == currentPlayer &&
        board[2][0] == currentPlayer)
        return true;

    return false;
}

////////////////////////////////////////////////
bool checkDraw() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return false;
    return true;
}

////////////////////////////////////////////////
int main() {

    Start();
    symbol();

    int choice;
    bool validMove;

    while (true) {
        clearScreen();
        displayBoard();

        do {
            validMove = makeMove();
            if (!validMove) {
                cout << " WARNING: Invalid move! Choose a free position between 1 and 9.\n";
            }
        } while(!validMove);

        clearScreen();
        displayBoard();

        if (checkWin()) {
            cout << "\nPlayer " << currentPlayer << " wins! \n";
            break;
        }

        if (checkDraw()) {
            cout << "\nIt's a draw! \n";
            break;
        }

        switchPlayer();
    }

    cout << "\nPress Enter to exit...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();

    return 0;
}
