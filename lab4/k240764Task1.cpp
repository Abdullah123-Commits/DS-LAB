#include <iostream>
using namespace std;

// Insertion Sort for ascending order
void InsertionSort(float arr[], int n) {
    for (int i = 1; i < n; i++) {
        float key = arr[i];  // should be float, not int
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Binary Search to find score
int BinarySearch(float arr[], int n, float target) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid] == target)
            return mid;  // found
        else if (arr[mid] < target)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;  // not found
}

int main() {
    int sizeOfArray;
    cout << "Enter the size of the array: ";
    cin >> sizeOfArray;

    float arr[sizeOfArray];

    // Input student marks
    for (int i = 0; i < sizeOfArray; i++) {
        cout << "Enter the " << i + 1 << "th entry for student marks: ";
        cin >> arr[i];
    }

    // Display original array
    cout << "\nOriginal Scores:\n";
    for (int i = 0; i < sizeOfArray; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    // Sort the array
    InsertionSort(arr, sizeOfArray);

    // Display sorted array
    cout << "\nSorted Scores (Ascending):\n";
    for (int i = 0; i < sizeOfArray; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    // Search for a score
    float targetScore;
    cout << "\nEnter the score to search for: ";
    cin >> targetScore;

    int index = BinarySearch(arr, sizeOfArray, targetScore);

    if (index != -1) {
        // Rank is index + 1 (1-based)
        cout << "Score found. Student's rank is: " << index + 1 << endl;
    } else {
        cout << "Score not found." << endl;
    }

    return 0;
}

