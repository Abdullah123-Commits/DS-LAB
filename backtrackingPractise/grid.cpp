#include <iostream>
#include <string>
using namespace std;

void print(int** arr, int sr, int sc, int er, int ec, string res="") {
    // base case
    if ((sr>er) || (sc>ec)) return;
    // base case (success)
    if (sr == er && sc == ec) {
        // print the res string and then return
        cout << res << endl;
        return;
    }
    // at any instance , the total no. of ways to get to destination is the sum of possible ways from right & down 
    // down call => sc + 1 
    print(arr, sr, sc+1, er, ec,res+"R");
    // right / forward call 
    print(arr, sr+1, sc, er, ec,res+"D");
    
}

int getPaths(int** arr, int sr, int sc, int er, int ec) {
    // base case
    if ((sr>er) || (sc>ec)) return 0;
    // base case (success)
    if (sr == er && sc == ec) return 1;
    // at any instance , the total no. of ways to get to destination is the sum of possible ways from right & down 
    // down call => sc + 1 
    int down =  getPaths(arr, sr, sc+1, er, ec);
    // right / forward call 
    int right =  getPaths(arr, sr+1, sc, er, ec);
    return down+right;
}

int main() {
    int rows = 3;
    int cols = 3;
    // dMA For given maze
    int** arr = new int*[rows];
    for (int i=0; i<rows; i++) {
        arr[i] = new int[cols];
    }
    print(arr, 1,2,2,2); // (1,2) => (2,2)

    // when done with testing so de allocate the 2d array
    for (int i=0; i<3; i++) {
        delete[] arr[i];
    }
    delete[] arr;
    return 0;
}