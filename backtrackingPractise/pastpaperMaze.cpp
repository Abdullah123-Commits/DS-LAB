#include <iostream>
using namespace std;

const int ROWS = 5;
const int COLS = 5;

void squirrel(char arr[ROWS][COLS], int solArr[ROWS][COLS], int sr, int sc, int squirrelTarget, string res = "", int currentScore = 0) {
    // Base cases
    if (sr < 0 || sc < 0 || sr >= ROWS || sc >= COLS) return;
    if (arr[sr][sc] == 'T' || solArr[sr][sc] == -1) return;

    int newScore = currentScore;
    if (arr[sr][sc] == 'A') newScore++;

    if (newScore == squirrelTarget) {
        cout << "Squirrel Path: " << res << endl;
        return;
    }

    solArr[sr][sc] = -1; // mark visited

    squirrel(arr, solArr, sr + 1, sc, squirrelTarget, res + "D", newScore); // Down
    squirrel(arr, solArr, sr - 1, sc, squirrelTarget, res + "U", newScore); // Up
    squirrel(arr, solArr, sr, sc + 1, squirrelTarget, res + "R", newScore); // Right
    squirrel(arr, solArr, sr, sc - 1, squirrelTarget, res + "L", newScore); // Left

    solArr[sr][sc] = 0; // backtrack - CORRECTED
}

void fox(char arr[ROWS][COLS], int solArr[ROWS][COLS], int sr, int sc, int foxTarget, string res = "", int currentScore = 0) {
    // Base cases
    if (sr < 0 || sc < 0 || sr >= ROWS || sc >= COLS) return;
    if (arr[sr][sc] == 'T' || solArr[sr][sc] == -1) return;

    int newScore = currentScore;
    if (arr[sr][sc] == 'G') newScore++;

    if (newScore == foxTarget) {
        cout << "Fox Path: " << res << endl;
        return;
    }

    solArr[sr][sc] = -1; // mark visited

    fox(arr, solArr, sr + 1, sc, foxTarget, res + "D", newScore); // Down
    fox(arr, solArr, sr - 1, sc, foxTarget, res + "U", newScore); // Up
    fox(arr, solArr, sr, sc + 1, foxTarget, res + "R", newScore); // Right
    fox(arr, solArr, sr, sc - 1, foxTarget, res + "L", newScore); // Left

    solArr[sr][sc] = 0; // backtrack - CORRECTED
}

void printGrid(char grid[ROWS][COLS]) {
    cout << "Forest Grid:" << endl;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            cout << grid[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

int main() {
    char forest[ROWS][COLS] = {
        {'S', 'A', 'A', 'A', 'A'},
        {'A', 'G', 'A', 'T', 'G'},
        {'A', 'A', 'A', 'A', 'F'},
        {'A', 'A', 'A', 'T', 'G'},
        {'A', 'T', 'G', 'G', 'G'}
    };

    int squirrelSol[ROWS][COLS] = {0};
    int foxSol[ROWS][COLS] = {0};

    printGrid(forest);

    cout << "Squirrel starting at (0,0) - looking for 7 acorns:" << endl;
    squirrel(forest, squirrelSol, 0, 0, 7);
    
    cout << "\nFox starting at (2,4) - looking for 6 gems:" << endl;
    fox(forest, foxSol, 2, 4, 6);

    return 0;
}