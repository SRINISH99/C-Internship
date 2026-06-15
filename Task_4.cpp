#include <iostream>
using namespace std;

char board[3][3];
char player;

void initializeBoard() {
    char ch = '1';
    for(int i = 0; i < 3; i++)
        for(int j = 0; j < 3; j++)
            board[i][j] = ch++;
}

void displayBoard() {
    cout << "\n";
    for(int i = 0; i < 3; i++) {
        cout << " " << board[i][0] << " | " << board[i][1] << " | " << board[i][2] << endl;
        if(i < 2) cout << "---|---|---" << endl;
    }
    cout << "\n";
}

bool checkWin() {
    for(int i = 0; i < 3; i++) {
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return true;
        if(board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return true;
    }

    if(board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return true;

    if(board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return true;

    return false;
}

bool makeMove(int pos) {
    int row = (pos - 1) / 3;
    int col = (pos - 1) % 3;

    if(board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = player;
        return true;
    }
    return false;
}

int main() {
    char replay;

    do {
        initializeBoard();
        player = 'X';
        int moves = 0, pos;

        while(true) {
            displayBoard();

            cout << "Player " << player << ", Enter Position (1-9): ";
            cin >> pos;

            if(pos < 1 || pos > 9 || !makeMove(pos)) {
                cout << "Invalid Move! Try Again.\n";
                continue;
            }

            moves++;

            if(checkWin()) {
                displayBoard();
                cout << "Player " << player << " Wins!\n";
                break;
            }

            if(moves == 9) {
                displayBoard();
                cout << "Game Draw!\n";
                break;
            }

            player = (player == 'X') ? 'O' : 'X';
        }

        cout << "\nPlay Again? (Y/N): ";
        cin >> replay;

    } while(replay == 'Y' || replay == 'y');

    cout << "Thank You for Playing!\n";
    return 0;
}