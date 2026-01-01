#include <iostream>
#include <cmath>

using namespace std;

/**
 * Node for the linked list in separate chaining
 * Stores a key-value pair (number and its frequency)
 */
struct ListNode {
    int key;
    int frequency;
    ListNode* next;
    
    ListNode(int k) : key(k), frequency(1), next(nullptr) {}
};

/**
 * Hash Table with Separate Chaining for frequency counting
 */
class FrequencyHashTable {
private:
    ListNode** table;  // Array of linked list pointers
    int size;          // Size of the hash table
    
    /**
     * Hash function to map keys to table indices
     * Uses absolute value to handle negative numbers properly
     */
    int hashFunction(int key) {
        return abs(key) % size;
    }
    
public:
    /**
     * Constructor to initialize hash table
     */
    FrequencyHashTable(int tableSize) : size(tableSize) {
        table = new ListNode*[size]();  // Initialize all pointers to nullptr
    }
    
    /**
     * Destructor to free allocated memory
     */
    ~FrequencyHashTable() {
        for (int i = 0; i < size; i++) {
            ListNode* current = table[i];
            while (current != nullptr) {
                ListNode* temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table;
    }
    
    /**
     * Insert or update frequency of a number
     */
    void insert(int key) {
        int index = hashFunction(key);
        ListNode* current = table[index];
        
        // Search for existing key in the chain
        while (current != nullptr) {
            if (current->key == key) {
                // Key found - increment frequency
                current->frequency++;
                return;
            }
            current = current->next;
        }
        
        // Key not found - insert new node at beginning
        ListNode* newNode = new ListNode(key);
        newNode->next = table[index];
        table[index] = newNode;
    }
    
    /**
     * Find the most frequent element
     * If multiple elements have same highest frequency, return the largest
     */
    int findMostFrequent() {
        int maxFreq = 0;
        int result = -2147483648;  // INT_MIN equivalent (Smallest value)
        
        // Iterate through all buckets
        for (int i = 0; i < size; i++) {
            ListNode* current = table[i];
            while (current != nullptr) {
                int num = current->key;
                int freq = current->frequency;
                
                // Update result based on frequency and value
                if (freq > maxFreq) {
                    maxFreq = freq;
                    result = num;
                } else if (freq == maxFreq && num > result) {
                    result = num;
                }
                
                current = current->next;
            }
        }
        
        return result;
    }
    
    /**
     * Utility function to display hash table contents (for debugging)
     */
    void display() {
        cout << "Hash Table Contents:" << endl;
        for (int i = 0; i < size; i++) {
            if (table[i] != nullptr) {
                cout << "Bucket " << i << ": ";
                ListNode* current = table[i];
                while (current != nullptr) {
                    cout << "(" << current->key << ", " << current->frequency << ") ";
                    current = current->next;
                }
                cout << endl;
            }
        }
    }
};

/**
 * Main function to find most frequent element in array
 */
int mostFrequentElement(int arr[], int n) {
    // Handle empty array case
    if (n == 0) {
        return -2147483648;  // INT_MIN equivalent
    }
    
    // Create hash table with size approximately 2*n
    FrequencyHashTable ht(n * 2);
    
    // Insert all elements into hash table
    for (int i = 0; i < n; i++) {
        ht.insert(arr[i]);
    }
    
    // Find and return the most frequent element
    return ht.findMostFrequent();
}

/**
 * Test function to demonstrate the solution
 */
void testMostFrequent() {
    cout << "=== Testing Most Frequent Element Finder ===" << endl;
    
    // Test Case 1: Positive numbers only
    int arr1[] = {1, 2, 3, 2, 1, 2};
    int n1 = sizeof(arr1) / sizeof(arr1[0]);
    cout << "Array 1: {1, 2, 3, 2, 1, 2}" << endl;
    cout << "Most Frequent: " << mostFrequentElement(arr1, n1) << " (Expected: 2)" << endl << endl;
    
    // Test Case 2: Mixed positive and negative numbers
    int arr2[] = {1, -1, 2, -1, 3, -1};
    int n2 = sizeof(arr2) / sizeof(arr2[0]);
    cout << "Array 2: {1, -1, 2, -1, 3, -1}" << endl;
    cout << "Most Frequent: " << mostFrequentElement(arr2, n2) << " (Expected: -1)" << endl << endl;
    
    // Test Case 3: All negative numbers
    int arr3[] = {-5, -3, -5, -2, -3, -5};
    int n3 = sizeof(arr3) / sizeof(arr3[0]);
    cout << "Array 3: {-5, -3, -5, -2, -3, -5}" << endl;
    cout << "Most Frequent: " << mostFrequentElement(arr3, n3) << " (Expected: -5)" << endl << endl;
    
    // Test Case 4: Tie case - same frequency, return largest
    int arr4[] = {1, 2, 3, 1, 2};
    int n4 = sizeof(arr4) / sizeof(arr4[0]);
    cout << "Array 4: {1, 2, 3, 1, 2}" << endl;
    cout << "Most Frequent: " << mostFrequentElement(arr4, n4) << " (Expected: 2)" << endl << endl;
    
    // Test Case 5: Single element
    int arr5[] = {42};
    int n5 = sizeof(arr5) / sizeof(arr5[0]);
    cout << "Array 5: {42}" << endl;
    cout << "Most Frequent: " << mostFrequentElement(arr5, n5) << " (Expected: 42)" << endl << endl;
    
    // Test Case 6: All elements same frequency, return largest number
    int arr6[] = {5, 3, 5, 3, 1, 1};
    int n6 = sizeof(arr6) / sizeof(arr6[0]);
    cout << "Array 6: {5, 3, 5, 3, 1, 1}" << endl;
    cout << "Most Frequent: " << mostFrequentElement(arr6, n6) << " (Expected: 5)" << endl << endl;
    
    // Test Case 7: Large negative numbers
    int arr7[] = {-1000, -500, -1000, -500, -1000};
    int n7 = sizeof(arr7) / sizeof(arr7[0]);
    cout << "Array 7: {-1000, -500, -1000, -500, -1000}" << endl;
    cout << "Most Frequent: " << mostFrequentElement(arr7, n7) << " (Expected: -1000)" << endl << endl;
}

int main() {
    // Run test cases
    testMostFrequent();
    return 0;
}