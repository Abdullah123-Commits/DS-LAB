#include <iostream>
using namespace std;

int getLeftChild(int arr[], int sizeOfArr, int index) {
    int ans=0;
    if ((2*index+1)<sizeOfArr) {
        ans = arr[2*index+1];
    }
    return ans;
}
int getLeftChildIndex(int index) {
    return 2*index+1;
}
int getRightChildIndex(int index) {
    return 2*index+2;
}

int getRightChild(int arr[], int sizeOfArr, int index) {
    int ans = 0;
    if ((2*index+2)<sizeOfArr) {
        ans = arr[2*index+2];
    }
    return ans;
}
int findGreaterBetweenTwoChildren(int child1, int child2) {
    return (child1>child2) ? child1 : child2;
}

void makeMaxHeap(int arr[], int sizeOfArr) {
    bool swapped = false;
    int leftChild; int rightChild; int parent; int leftChildIdx; int rightChildIdx; int parentIdx; int Greater;
    for (int idx=0; idx<sizeOfArr/2; idx++) {
        leftChildIdx = getLeftChildIndex(idx);
        rightChildIdx = getRightChildIndex(idx);
        parentIdx = idx;
        parent = arr[idx];
        leftChild = getLeftChild(arr, sizeOfArr, idx);
        rightChild = getRightChild(arr, sizeOfArr,idx);
        Greater = findGreaterBetweenTwoChildren(leftChild, rightChild);
        if (parent < Greater) {
            swapped = true;
            if (Greater == arr[leftChildIdx]) {
                swap(arr[parentIdx], arr[leftChildIdx]);
                // makeMaxHeap(arr, sizeOfArr);             // REMOVED THESE RECURSIVE CALLS FROM HERE DUE TO COMPLEXITY OF TIME
            } else if (Greater == arr[rightChildIdx]) {
                swap(arr[parentIdx], arr[rightChildIdx]);
                // makeMaxHeap(arr, sizeOfArr);             // REMOVED THESE RECURSIVE CALLS FROM HERE DUE TO COMPLEXITY OF TIME
            }
        }
    }
    if (swapped) makeMaxHeap(arr, sizeOfArr);
    return;
}
void display(int arr[], int n) {
    // cout << "dbg 4\n";
    for (int i=0; i<n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
    return;
}
void takeinputInArray(int arr[], int sizeOfArr) {
    for (int i=0; i<sizeOfArr; i++) {
        cout << "Enter " << i+1 << "element of your array:\n";
        cin >> arr[i];
    }
    return;
}

int main() {
    int minHeap[7] = {1, 3, 2, 7, 6, 4, 5};
    int sizeOfArr = 7;
    cout<<"BEFORE :\n";
    display(minHeap, sizeOfArr);
    makeMaxHeap(minHeap, sizeOfArr);
    cout<<"AFTER :\n";
    display(minHeap, sizeOfArr);
    return 0;
}