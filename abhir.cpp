#include <iostream>
using namespace std;

class NQueens {
private:
    int N;
    int board[10][10]; // Fixed size board (adjust if needed)
    int solutions[100][10][10]; // To store multiple solutions
    int solutionCount; // Count of solutions

    bool isSafe(int row, int col) {
        // Check column
        for (int i = 0; i < row; i++) {
            if (board[i][col] == 1) {
                return false;
            }
        }
        // Check upper left diagonal
        for (int i = row, j = col; i >= 0 && j >= 0; i--, j--) {
            if (board[i][j] == 1) {
                return false;
            }
        }
        // Check upper right diagonal
        for (int i = row, j = col; i >= 0 && j < N; i--, j++) {
            if (board[i][j] == 1) {
                return false;
            }
        }
        return true;
    }

    void addSolution() {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                solutions[solutionCount][i][j] = board[i][j];
            }
        }
        solutionCount++;
    }

    void solve(int row) {
        if (row == N) {
            addSolution();
            return;
        }

        for (int col = 0; col < N; col++) {
            if (isSafe(row, col)) {
                board[row][col] = 1;
                solve(row + 1);
                board[row][col] = 0; // Backtrack
            }
        }
    }

public:
    NQueens(int n) : N(n), solutionCount(0) {
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                board[i][j] = 0;
            }
        }
    }

    void solveNQueens() {
        solve(0);
        if (solutionCount == 0) {
            cout << "No solutions exist." << endl;
        } else {
            cout << "Total solutions: " << solutionCount << endl;
            for (int k = 0; k < solutionCount; k++) {
                cout << "Solution " << k + 1 << ":" << endl;
                for (int i = 0; i < N; i++) {
                    for (int j = 0; j < N; j++) {
                        if (solutions[k][i][j] == 1) {
                            cout << " ♛ ";
                        } else {
                            cout << " □ " ;
                        }
                    }
                    cout << endl;
                }
                cout << endl;
            }
        }
    }
};

int main() {
    int n = 4; // You can change the board size
    NQueens nQueens(n);
    nQueens.solveNQueens();
    return 0;
}