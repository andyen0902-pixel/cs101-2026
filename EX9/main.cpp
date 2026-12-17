#include <iostream>
#include <limits>
using namespace std;

class TicTacToe {
private:
    char board[9];
    char currentPlayer;

public:
    TicTacToe() {
        for (int i = 0; i < 9; i++) {
            board[i] = '1' + i;
        }
        currentPlayer = 'X';
    }

    void displayBoard() {
        cout << "-- Tic Tac Toe -- CSIE@CGU" << endl;
        cout << "Player 1 (X) - Player 2 (O)" << endl;

        for (int row = 0; row < 3; row++) {
            for (int line = 0; line < 3; line++) {
                for (int col = 0; col < 3; col++) {
                    int i = row * 3 + col;

                    if (line == 1) {
                        cout << " " << board[i] << "  ";
                    } else {
                        cout << "    ";
                    }

                    cout << "■";

                    if (col < 2) cout << "   ";
                }
                cout << endl;
            }

            if (row < 2) {
                cout << "------------------------" << endl;
            }
        }
        cout << endl;
    }

    bool checkWin() {
        int win[8][3] = {
            {0,1,2}, {3,4,5}, {6,7,8},
            {0,3,6}, {1,4,7}, {2,5,8},
            {0,4,8}, {2,4,6}
        };

        for (int i = 0; i < 8; i++) {
            if (board[win[i][0]] == currentPlayer &&
                board[win[i][1]] == currentPlayer &&
                board[win[i][2]] == currentPlayer) {
                return true;
            }
        }

        return false;
    }

    bool checkDraw() {
        for (int i = 0; i < 9; i++) {
            if (board[i] >= '1' && board[i] <= '9') {
                return false;
            }
        }
        return true;
    }

    void makeMove() {
        int position;

        while (true) {
            cout << "Player "
                 << (currentPlayer == 'X' ? 1 : 2)
                 << ", 請輸入 [1~9] 的數字：";

            if (!(cin >> position)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "請重新輸入下一步" << endl;
                continue;
            }

            if (position < 1 || position > 9 ||
                board[position - 1] == 'X' ||
                board[position - 1] == 'O') {
                cout << "請重新輸入下一步" << endl;
                continue;
            }

            board[position - 1] = currentPlayer;
            break;
        }
    }

    void play() {
        while (true) {
            displayBoard();
            makeMove();

            if (checkWin()) {
                displayBoard();
                cout << "==>Player "
                     << (currentPlayer == 'X' ? 1 : 2)
                     << " win!" << endl;
                break;
            }

            if (checkDraw()) {
                displayBoard();
                cout << "==>Game draw!" << endl;
                break;
            }

            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }
};

int main() {
    TicTacToe game;
    game.play();

    return 0;
}
