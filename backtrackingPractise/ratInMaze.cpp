#include <iostream>
using namespace std;


bool isSafe(int** arr, int x, int y, int n) {
    if (x<n && y<n && arr[x][y] == 1) {
        return true;
    }
    return false;
}

bool ratinMaze(int** arr, int x, int y, int n, int** solArr) {
    if ((x == (n-1)) && (y == (n-1))) {
        solArr[x][y] = 1;
        return true;
    }

    if (isSafe(arr,x,y,n)) {
        solArr[x][y] = 1;

        if (ratinMaze(arr, x+1, y, n, solArr)) {
            return true;
        }

        if (ratinMaze(arr, x, y+1, n, solArr)) {
            return true;
        }

        solArr[x][y] = 0;// backtracking
        return false;
    }
    return false;
}

int main() {
    // testing the code
    int rows = 3;
    int cols = 3;
    // dMA For given maze
    int** arr = new int*[rows];
    for (int i=0; i<cols; i++) {
        arr[i] = new int[cols];
    }
    // DMA for solution maze
    int** solArr = new int*[rows];
    for (int i=0; i<cols; i++) {
        solArr[i] = new int[cols];
    }
    // PLACE THE OBSTACLES AND PATH POSSIBLITIES IN THE MAZE
    arr[0][0] = 1;
    arr[0][1] = 0;
    arr[0][2] = 0;
    arr[1][0] = 1;
    arr[1][1] = 1;
    arr[1][2] = 0;
    arr[2][0] = 0;
    arr[2][1] = 1;
    arr[2][2] = 1;
    
    if (ratinMaze(arr, 0, 0, 3, solArr)) {
        cout << "The rat has passed the maze successfully!" << endl;
        // display the path the rat took
        for (int i=0; i<3; i++) {
            for (int j=0; j<3; j++) {
                cout << solArr[i][j];
            }
            cout << endl;
        }
    } else {
        cout << "Oops!, the rat can't escape the maze" << endl;
    }
    // when done with testing so de allocate the 2d array
    for (int i=0; i<3; i++) {
        delete[] arr[i];
    }
    delete[] arr;

    for (int i=0; i<3; i++) {
        delete[] solArr[i];
    }
    delete[] solArr;

    return 0;
}