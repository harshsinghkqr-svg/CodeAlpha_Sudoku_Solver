#include <iostream>
using namespace std;

const int N = 9;

// print sudoku
void printGrid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        if (i % 3 == 0 && i != 0)
            cout << "------+-------+------\n";

        for (int j = 0; j < N; j++) {
            if (j % 3 == 0 && j != 0)
                cout << "| ";

            cout << (grid[i][j] == 0 ? '.' : char(grid[i][j] + '0')) << " ";
        }
        cout << endl;
    }
}

// check if number can be placed
bool isSafe(int grid[N][N], int row, int col, int num) {

    for (int x = 0; x < 9; x++) {
        if (grid[row][x] == num || grid[x][col] == num)
            return false;
    }

    int sr = row - row % 3;
    int sc = col - col % 3;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[sr + i][sc + j] == num)
                return false;

    return true;
}

// find empty cell
bool findEmpty(int grid[N][N], int &row, int &col) {
    for (row = 0; row < 9; row++)
        for (col = 0; col < 9; col++)
            if (grid[row][col] == 0)
                return true;

    return false;
}

// backtracking solver
bool solve(int grid[N][N]) {
    int row, col;

    if (!findEmpty(grid, row, col))
        return true;

    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;

            if (solve(grid))
                return true;

            grid[row][col] = 0; // undo
        }
    }

    return false;
}

// user input
void takeInput(int grid[N][N]) {
    cout << "\nEnter puzzle (0 for empty):\n";

    for (int i = 0; i < 9; i++) {
        cout << "Row " << i + 1 << ": ";
        for (int j = 0; j < 9; j++) {
            cin >> grid[i][j];

            if (grid[i][j] < 0 || grid[i][j] > 9) {
                cout << "Invalid! Try again\n";
                j--;
            }
        }
    }
}

int main() {
    int grid[N][N];
    int choice;

    cout << "\n=== Sudoku Solver ===\n";
    cout << "1. Sample Puzzle\n";
    cout << "2. Enter Your Own\n";
    cout << "Choice: ";
    cin >> choice;

    if (choice == 2) {
        takeInput(grid);
    } else {
        int sample[N][N] = {
            {5,3,0,0,7,0,0,0,0},
            {6,0,0,1,9,5,0,0,0},
            {0,9,8,0,0,0,0,6,0},
            {8,0,0,0,6,0,0,0,3},
            {4,0,0,8,0,3,0,0,1},
            {7,0,0,0,2,0,0,0,6},
            {0,6,0,0,0,0,2,8,0},
            {0,0,0,4,1,9,0,0,5},
            {0,0,0,0,8,0,0,7,9}
        };

        for (int i = 0; i < 9; i++)
            for (int j = 0; j < 9; j++)
                grid[i][j] = sample[i][j];
    }

    cout << "\nGiven Puzzle:\n";
    printGrid(grid);

    if (solve(grid)) {
        cout << "\nSolved:\n";
        printGrid(grid);
    } else {
        cout << "\nNo solution exists.\n";
    }

    return 0;
}