                        /*A weather station records the temperature of a city for 7 days with 3 readings per
                        day (morning, afternoon, night). Store this data in a dynamic 2D Array and find the 
                        hottest and coldest reading of the week.*/
#include <iostream>
#include <limits.h>
using namespace std;

int main() {
    int rows=7;
    int cols=3;
    int **arr = new int*[rows]; // allocate memory for 7 pointers ; one for each row
    // allocating memory for 3 columns in each row
    for (int i=0; i<rows; i++) {
        arr[i] = new int[cols];
    }
    // take user input for temperature
    for (int i=0; i<rows; i++) {
        for (int j=0; j<cols; j++) {
            cout << "Enter the temperature reading for " << i+1 << " row and " << j+1 << " columns for that row: " << endl;
            cin >> arr[i][j];
        }
    }
    // displaying elements of array
    for (int i=0; i<rows; i++) {
        for (int j=0; j<cols; j++) {
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }
    int hottestReading = INT_MIN;
    int coldestReading = INT_MAX;
    // Traverse at each index of array to find out the hottest & coldest reading
    for (int i=0; i<rows; i++) {
        for (int j=0; j<cols; j++) {
            if (arr[i][j] > hottestReading) {
                hottestReading = arr[i][j];
            }
            if (arr[i][j] < coldestReading) {
                coldestReading = arr[i][j];
            }
        }
    }
    // printing results
    cout << "The hottest value of the data is: " << hottestReading << endl;
    cout << "The Coldest value of the data is: " << coldestReading << endl;
    for (int i=0; i<rows; i++) {
        delete[] arr[i];
    }
    delete[] arr;
    return 0;
}
