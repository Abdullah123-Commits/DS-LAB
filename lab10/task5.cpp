#include <iostream>
using namespace std;

int findMaxIndexAndPutGarbage(int arr[] , int sizeOfArr) {
    int mx = -99999;                                    // assuming no value less than this exist in arr
    int temp=arr[sizeOfArr-1];
    int tempIdx = sizeOfArr-1;
    int maxIndex = -99999;
    for (int i=sizeOfArr-1; i>=0; i--) {
        if (arr[i] > mx) {
            // temp acts as a backup holder of data in order to replace the old max found whenver max is updated.
            arr[tempIdx] = temp;
            temp = arr[i];
            tempIdx = i;
            mx = arr[i];
            maxIndex = i;
            arr[i] = -99999;
        }
    }
    return maxIndex;
}
int findMax(int arr[], int sizeOfArr) {
    int max = -99999;
    for (int i=0; i<sizeOfArr; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}
void findTopKHighFreqElements(int ans[], int k, int arr[], int sizeOfArr) {
    int ansArrFillingIdx = 0;
    // k is the size of ans arr
    int mx = findMax(arr, sizeOfArr);
    int sizeOfFreqArr = mx+1;
    int freqArr[sizeOfFreqArr] = {0};
    for (int i=0; i<sizeOfArr; i++) {
        freqArr[arr[i]] ++;
    }
    for (int i=0; i<k; i++) {
        ans[ansArrFillingIdx] = findMaxIndexAndPutGarbage(freqArr, sizeOfFreqArr);
        ansArrFillingIdx += 1;
    }
    cout << "Top " << k <<  " elements :\n";
    // printing the top k reqd elements (the actual demand/ answer to/of the question)
    for (int i=0; i<k; i++) {
        cout<<ans[i] << " ";
    }
    return;
}

int main() {
    int arr[10] = {1,2,1,2,4,5,5,4,1,3}; // 1 => 3   | 2 => 2   | 4  => 2   | 5 => 2   |    3 => 1
    cout <<  "Initial Array:" << endl;
    for (int i=0; i<10; i++) {
        cout<<arr[i] << " " ;
    }
    cout << endl;
    int sizeOfArr = 10;
    int k=3;
    int ans[k];
    findTopKHighFreqElements(ans,k,arr,sizeOfArr);
    return 0;
}