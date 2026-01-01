#include <iostream>
#include <cmath>
using namespace std;

const int TABLE_SIZE = 1009; // prime number for better distribution

// Hash table arrays
int hashTable[TABLE_SIZE];
bool occupied[TABLE_SIZE];

// Simple hash function
int hashFunc(int key) {
    // handle negatives consistently
    if (key < 0) key = -key;
    return key % TABLE_SIZE;
}

// Insert into hash table using linear probing
void insertHash(int key) {
    int idx = hashFunc(key);
    while (occupied[idx]) {
        if (hashTable[idx] == key) return; // already present
        idx = (idx + 1) % TABLE_SIZE;
    }
    hashTable[idx] = key;
    occupied[idx] = true;
}

// Search in hash table using linear probing
bool searchHash(int key) {
    int idx = hashFunc(key);
    int start = idx;
    while (occupied[idx]) {
        if (hashTable[idx] == key) return true;
        idx = (idx + 1) % TABLE_SIZE;
        if (idx == start) break; // full cycle
    }
    return false;
}

int main() {
    int m, n;
    cout << "Enter size of array a: ";
    cin >> m;
    int a[1000];
    cout << "Enter elements of array a: ";
    for (int i = 0; i < m; i++) {
        cin >> a[i];
        insertHash(a[i]); // build hash table
    }

    cout << "Enter size of array b: ";
    cin >> n;
    int b[1000];
    cout << "Enter elements of array b: ";
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }

    bool subset = true;
    for (int i = 0; i < n; i++) {
        if (!searchHash(b[i])) {
            subset = false;
            break;
        }
    }

    if (subset) {
        cout << "b[] is a subset of a[].\n";
    } else {
        cout << "b[] is NOT a subset of a[].\n";
    }

    return 0;
}
