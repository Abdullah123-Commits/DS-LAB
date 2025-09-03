/*
A customer performs N transactions in a day. Store them in a dynamic array and calculate the
total balance at the end of the day.

*/
#include <iostream>
using namespace std;

int main() {
    int size;
    cout << "enter the number of transactions you want to make today: " << endl;
    cin >> size;
    float *arr = new float[size];

    // user input
    float totalBalance=0;
    for (int i=0; i<size; i++) {
        cout << "enter the value of " << i+1 << "th transaction for the day: ";
cin >> arr[i];
totalBalance += arr[i];
    }
    cout << "The total balance of the transactions made in a day = " << totalBalance << endl;
    // delete the heap memory
    delete[] arr;
    return 0;
}
