#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>
using namespace std;


const char PLAYER_X = 'X';
const char PLAYER_O = 'O';
const char EMPTY = ' ';


const int WIN_LINES[8][3] = {
    {0,1,2},{3,4,5},{6,7,8},
    {0,3,6},{1,4,7},{2,5,8},
    {0,4,8},{2,4,6}
};

void printBoard(const vector<char>& board) {
    cout << "\n";
    for (int i = 0; i < 9; i++) {
        cout << " " << (board[i] == EMPTY ? char('1' + i) : board[i]) << " ";
        if (i % 3 != 2) cout << "|";
        if (i % 3 == 2 && i != 8) cout << "\n---+---+---\n";
    }
    cout << "\n\n";
}

bool isWinner(const vector<char>& board, char player) {
    for (const auto& line : WIN_LINES) {
        if (board[line[0]] == player && board[line[1]] == player && board[line[2]] == player)
            return true;
    }
    return false;
}

bool isFull(const vector<char>& board) {
    for (char cell : board) {
        if (cell == EMPTY) {
            return false;
        }
    }
    return true;
}


int getBestMove(const vector<char>& board) {

    for (const auto& line : WIN_LINES) {
        int countO = 0;
        int emptyIndex = -1;
        for (int i = 0; i < 3; ++i) {
            if (board[line[i]] == PLAYER_O) countO++;
            else if (board[line[i]] == EMPTY) emptyIndex = line[i];
        }
        if (countO == 2 && emptyIndex != -1) {
            return emptyIndex;
        }
    }


    for (const auto& line : WIN_LINES) {
        int countX = 0;
        int emptyIndex = -1;
        for (int i = 0; i < 3; ++i) {
            if (board[line[i]] == PLAYER_X) countX++;
            else if (board[line[i]] == EMPTY) emptyIndex = line[i];
        }
        if (countX == 2 && emptyIndex != -1) {
            return emptyIndex;
        }
    }


    if (board[4] == EMPTY) {
        return 4;
    }


    vector<int> corners = {0, 2, 6, 8};
    for (int corner : corners) {
        if (board[corner] == EMPTY) {
            return corner;
        }
    }


    vector<int> sides = {1, 3, 5, 7};
    for (int side : sides) {
        if (board[side] == EMPTY) {
            return side;
        }
    }

    return -1;
}

void playTwoPlayers() {
    vector<char> board(9, EMPTY);
    char currentPlayer = PLAYER_X;

    while (true) {
        printBoard(board);
        cout << "Player " << currentPlayer << ", enter your move (1-9): ";
        int move;
        cin >> move;
        move--;

        if (move < 0 || move >= 9 || board[move] != EMPTY) {
            cout << "Invalid move. Try again.\n";
            continue;
        }

        board[move] = currentPlayer;

        if (isWinner(board, currentPlayer)) {
            printBoard(board);
            cout << "Player " << currentPlayer << " wins!\n";
            break;
        }
        if (isFull(board)) {
            printBoard(board);
            cout << "It's a draw!\n";
            break;
        }

        currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }
}

void playVsComputer() {
    vector<char> board(9, EMPTY);

    while (true) {
        printBoard(board);
        int move;
        cout << "Your move (1-9): ";
        cin >> move;
        move--;

        if (move < 0 || move >= 9 || board[move] != EMPTY) {
            cout << "Invalid move. Try again.\n";
            continue;
        }
        board[move] = PLAYER_X;

        if (isWinner(board, PLAYER_X)) {
            printBoard(board);
            cout << "You win!\n";
            break;
        }
        if (isFull(board)) {
            printBoard(board);
            cout << "It's a draw!\n";
            break;
        }

        int aiMove = getBestMove(board);
        board[aiMove] = PLAYER_O;
        cout << "Computer chose position " << (aiMove + 1) << "\n";

        if (isWinner(board, PLAYER_O)) {
            printBoard(board);
            cout << "Computer wins!\n";
            break;
        }
        if (isFull(board)) {
            printBoard(board);
            cout << "It's a draw!\n";
            break;
        }
    }
}

int main() {
    cout << "=== Tic-Tac-Toe (C++) ===\n";
    cout << "1. Two players (human vs human)\n";
    cout << "2. Play vs Computer (perfect AI)\n";
    cout << "Choose mode (1 or 2): ";

    int mode;
    cin >> mode;

    if (mode == 1) playTwoPlayers();
    else if (mode == 2) playVsComputer();
    else cout << "Invalid choice.\n";

    return 0;
}
