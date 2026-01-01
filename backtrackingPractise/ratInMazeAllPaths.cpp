#include <iostream>
#include <vector>
using namespace std;

void printAllPaths(int** arr, int x, int y, int n, string path, vector<string>& paths) {
    // Base case: destination reached
    if (x == n - 1 && y == n - 1) {
        paths.push_back(path);
        return;
    }

    // Move Down
    if (x + 1 < n && arr[x + 1][y] == 1) {
        printAllPaths(arr, x + 1, y, n, path + "D", paths);
    }

    // Move Right
    if (y + 1 < n && arr[x][y + 1] == 1) {
        printAllPaths(arr, x, y + 1, n, path + "R", paths);
    }
}

int main() {
    int n = 3;

    // Dynamic allocation of maze
    int** arr = new int*[n];
    for (int i = 0; i < n; i++) {
        arr[i] = new int[n];
    }

    // Maze input (1 = open, 0 = wall)
    arr[0][0] = 1;
    arr[0][1] = 1;
    arr[0][2] = 1;
    arr[1][0] = 1;
    arr[1][1] = 1;
    arr[1][2] = 1;
    arr[2][0] = 1;
    arr[2][1] = 1;
    arr[2][2] = 1;

    vector<string> paths;

    if (arr[0][0] == 1) {
        printAllPaths(arr, 0, 0, n, "", paths);
    }

    if (paths.empty()) {
        cout << "Oops! No paths found." << endl;
    } else {
        cout << "All possible paths from source to destination:" << endl;
        for (string p : paths) {
            cout << p << endl;
        }
    }

    // Memory cleanup
    for (int i = 0; i < n; i++) {
        delete[] arr[i];
    }
    delete[] arr;

    return 0;
}
