#include <iostream>
using namespace std;

const int MAX = 100;

void backtrack(int arr[], int n, int target, int combo[], int comboIndex, int start) {
    if (target == 0) {
        for (int i = 0; i < comboIndex; ++i) {
            cout << combo[i] << " ";
        }
        cout << endl;
        return;
    }

    for (int i = start; i < n; ++i) {
        if (arr[i] > target) continue;

        combo[comboIndex] = arr[i];
        backtrack(arr, n, target - arr[i], combo, comboIndex + 1, i);
    }
}

int main() {
    int arr[] = {2, 3, 6, 7};
    int n = sizeof(arr) / sizeof(arr[0]);
    int target = 7;
    int combo[MAX];

    cout << "Combinations summing to " << target << ":\n";
    backtrack(arr, n, target, combo, 0, 0);

    return 0;
}

