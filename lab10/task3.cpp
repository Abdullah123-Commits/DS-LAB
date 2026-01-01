#include <iostream>
using namespace std;

// Heap element stores value and which server it came from
struct HeapNode {
    int value;      // admission time
    int serverIdx;  // server number
    int elementIdx; // index in that server's array
};

// Swap two heap nodes
void swap(HeapNode &a, HeapNode &b) {
    HeapNode temp = a;
    a = b;
    b = temp;
}

// Min-heapify
void minHeapify(HeapNode heap[], int heapSize, int i) {
    int smallest = i;
    int left = 2*i + 1;
    int right = 2*i + 2;

    if(left < heapSize && heap[left].value < heap[smallest].value)
        smallest = left;
    if(right < heapSize && heap[right].value < heap[smallest].value)
        smallest = right;

    if(smallest != i) {
        swap(heap[i], heap[smallest]);
        minHeapify(heap, heapSize, smallest);
    }
}

// Build heap
void buildHeap(HeapNode heap[], int heapSize) {
    for(int i = heapSize/2 - 1; i >= 0; i--)
        minHeapify(heap, heapSize, i);
}

// Merge k sorted arrays
void mergeKSortedArrays(int arr[][5], int k, int n) {
    HeapNode heap[k]; // min-heap of size k

    // Initialize heap with first element of each server
    for(int i = 0; i < k; i++) {
        heap[i].value = arr[i][0];
        heap[i].serverIdx = i;
        heap[i].elementIdx = 0;
    }

    buildHeap(heap, k);

    int total = k * n;
    cout << "Merged hospital-wide report (chronological order): ";
    for(int count = 0; count < total; count++) {
        HeapNode root = heap[0];
        cout << root.value << " ";

        // Replace root with next element from same server
        if(root.elementIdx + 1 < n) {
            heap[0].value = arr[root.serverIdx][root.elementIdx + 1];
            heap[0].elementIdx = root.elementIdx + 1;
        } else {
            heap[0].value = 1e9; // a large number to mark "empty"
        }

        minHeapify(heap, k, 0);
    }
    cout << endl;
}

int main() {
    int k = 3; // 3 servers
    int n = 5; // 5 records per server

    // Example arrays (already sorted)
    int arr[3][5] = {
        {1, 4, 7, 10, 13},    // server 0
        {2, 5, 8, 11, 14},    // server 1
        {3, 6, 9, 12, 15}     // server 2
    };

    mergeKSortedArrays(arr, k, n);

    return 0;
}
