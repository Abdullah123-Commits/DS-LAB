                /*
                    A local bookstore wants to organize its books by price in ascending order. Write a program that accepts
                    the prices of n books and sorts them using Bubble Sort.
                */
#include <iostream>
using namespace std;

void bubbleSort (double* arr, int sizeOfArr) {
    if (sizeOfArr == 0 || sizeOfArr<0) {
        cout << "incorrect size , can't proceed with sorting..." << endl;
        return;
    }
    double temp;
    for (int i=0; i<sizeOfArr; i++) {
        for (int j=0; j<sizeOfArr-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                // swapping
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp; 
            }
        }
    }
}

void Display (double* arr, int sizeOfArr) {
    if (sizeOfArr == 0 || sizeOfArr<0) {
        cout << "Can't print since the array size is invalid..." << endl;
        return;
    }
    for (int i=0; i<sizeOfArr; i++) {
        cout << *(arr+i) << " , ";
    }
    cout << endl;

}

int main() {
    // take user input of the number of books for which the user wants to store data
    int numberOfBooks;
    cout << "Enter the number of Books for which you want to store the prices :" << endl;
    cin >> numberOfBooks;
    double* arr = new double[numberOfBooks];
    // loop to input the price of each book the user wants to store data.
    for (int i=0; i<numberOfBooks; i++) {
        cout << "Enter the price of book for " << i+1 << " th book:";
        cin >> arr[i];
    }
    // call display func after taking user input
    cout << "Before Sorting: " << endl;
    Display(arr, numberOfBooks);
    // call the sorting func
    bubbleSort(arr, numberOfBooks);
    //call Display after arraay has been sorted
    cout << "After sorting: " << endl;
    Display(arr, numberOfBooks);
    delete[] arr;
    return 0;
}
