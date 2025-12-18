// tic_tac_toe_minimax.cpp
// Compile: g++ -std=c++17 tic_tac_toe_minimax.cpp -o ttt
// Run: ./ttt

#include <bits/stdc++.h>
using namespace std;

const char HUMAN = 'X';
const char AI = 'O';
const char EMPTY = ' ';

void printBoard(const array<char,9>& b) {
    cout << "\n";
    for (int i=0;i<9;i++) {
        cout << " " << (b[i]==EMPTY ? char('1'+i) : b[i]) << " ";
        if (i%3 != 2) cout << "|";
        if (i%3 == 2 && i!=8) cout << "\n---+---+---\n";
    }
    cout << "\n\n";
}

bool isMovesLeft(const array<char,9>& board) {
    for (char c: board) if (c==EMPTY) return true;
    return false;
}

char checkWinner(const array<char,9>& b) {
    int wins[8][3] = {
        {0,1,2},{3,4,5},{6,7,8}, // rows
        {0,3,6},{1,4,7},{2,5,8}, // cols
        {0,4,8},{2,4,6}          // diagonals
    };
    for (auto &w : wins) {
        if (b[w[0]] != EMPTY && b[w[0]] == b[w[1]] && b[w[1]] == b[w[2]])
            return b[w[0]];
    }
    return EMPTY; // no winner yet
}

// Minimax returns score: +10 for AI win, -10 for human win, 0 for draw
int minimax(array<char,9>& board, bool isAITurn) {
    char winner = checkWinner(board);
    if (winner == AI) return 10;
    if (winner == HUMAN) return -10;
    if (!isMovesLeft(board)) return 0;

    if (isAITurn) {
        int best = -1000;
        for (int i=0;i<9;i++) {
            if (board[i]==EMPTY) {
                board[i] = AI;
                int val = minimax(board, false);
                board[i] = EMPTY;
                best = max(best, val);
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i=0;i<9;i++) {
            if (board[i]==EMPTY) {
                board[i] = HUMAN;
                int val = minimax(board, true);
                board[i] = EMPTY;
                best = min(best, val);
            }
        }
        return best;
    }
}

int findBestMove(array<char,9>& board) {
    int bestVal = -1000;
    int bestMove = -1;
    for (int i=0;i<9;i++) {
        if (board[i]==EMPTY) {
            board[i] = AI;
            int moveVal = minimax(board, false);
            board[i] = EMPTY;
            if (moveVal > bestVal) {
                bestVal = moveVal;
                bestMove = i;
            }
        }
    }
    return bestMove;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    array<char,9> board;
    board.fill(EMPTY);

    cout << "Welcome to Tic-Tac-Toe (You = X, Computer = O)\n";
    cout << "Enter cell number (1-9) to place your X.\n";
    cout << "Cells:\n 1 | 2 | 3\n---+---+---\n 4 | 5 | 6\n---+---+---\n 7 | 8 | 9\n";
    printBoard(board);

    // Let human start. You can change who starts if you want.
    while (true) {
        // Human move
        int humanMove;
        while (true) {
            cout << "Your move (1-9): ";
            if (!(cin >> humanMove)) {
                cout << "Invalid input. Exiting.\n";
                return 0;
            }
            if (humanMove < 1 || humanMove > 9) {
                cout << "Pick a number 1 to 9.\n";
                continue;
            }
            if (board[humanMove-1] != EMPTY) {
                cout << "Cell already used. Choose another.\n";
                continue;
            }
            board[humanMove-1] = HUMAN;
            break;
        }

        printBoard(board);
        if (checkWinner(board) == HUMAN) {
            cout << "Congratulations! You win! 🎉\n";
            break;
        }
        if (!isMovesLeft(board)) {
            cout << "It's a draw.\n";
            break;
        }

        // AI move
        cout << "Computer is thinking...\n";
        int aiMove = findBestMove(board);
        // Safety: if algorithm fails, pick first empty
        if (aiMove == -1) {
            for (int i=0;i<9;i++) if (board[i]==EMPTY) { aiMove = i; break; }
        }
        board[aiMove] = AI;
        cout << "Computer placed O in cell " << (aiMove+1) << ".\n";
        printBoard(board);

        if (checkWinner(board) == AI) {
            cout << "Computer wins. Better luck next time!\n";
            break;
        }
        if (!isMovesLeft(board)) {
            cout << "It's a draw.\n";
            break;
        }
    }

    cout << "Game Over. Thanks for playing!\n";
    return 0;
}
