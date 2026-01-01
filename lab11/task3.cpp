#include <iostream>

class HashTable {
private:
    int* table;
    int size;
    int count;
    double loadFactorThreshold;

    bool isPrime(int n) {
        if (n <= 1) return false;
        if (n <= 3) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;

        for (int i = 5; i * i <= n; i += 6) {
            if (n % i == 0 || n % (i + 2) == 0)
                return false;
        }
        return true;
    }

    int nextPrime(int n) {
        if (n <= 1) return 2;
        int prime = n;
        bool found = false;

        while (!found) {
            prime++;
            if (isPrime(prime))
                found = true;
        }
        return prime;
    }

    int hash(int key) {
        return key % size;
    }

    void resize() {
        int oldSize = size;
        int* oldTable = table;
    
        size = nextPrime(size * 2);
        table = new int[size];
        count = 0;
    
        for (int i = 0; i < size; i++) {
            table[i] = -1;
        }
    
        for (int i = 0; i < oldSize; i++) {
            if (oldTable[i] != -1) {
                insertWithoutResize(oldTable[i]);
            }
        }
    
        delete[] oldTable;
    }

    // Special insert for rehashing that doesn't trigger resize
    void insertWithoutResize(int key) {
        int index = hash(key);
        int originalIndex = index;
    
        while (table[index] != -1) {
            index = (index + 1) % size;
            if (index == originalIndex) {
                return;
            }
        }
    
        table[index] = key;
        count++;
    }

public:
    HashTable(int initialSize = 10, double threshold = 0.7) {
        size = initialSize;
        loadFactorThreshold = threshold;
        count = 0;
        table = new int[size];
        for (int i = 0; i < size; i++) {
            table[i] = -1;
        }
    }

    ~HashTable() {
        delete[] table;
    }

    void insert(int key) {
        double currentLoad = (double)count / size;
        if (currentLoad >= loadFactorThreshold) {
            std::cout << "Load factor " << currentLoad << " exceeds threshold. Resizing from " << size << " to ";
            resize();
            std::cout << size << std::endl;
        }
    
        int index = hash(key);
        int originalIndex = index;
    
        while (table[index] != -1) {
            index = (index + 1) % size;
            if (index == originalIndex) {
                std::cout << "Table is full!" << std::endl;
                return;
            }
        }
    
        table[index] = key;
        count++;
        std::cout << "Inserted " << key << " at index " << index << std::endl;
    }

    void display() {
        std::cout << "\nFinal Hash Table Contents:" << std::endl;
        std::cout << "Index\tValue" << std::endl;
        for (int i = 0; i < size; i++) {
            if (table[i] != -1) {
                std::cout << i << "\t" << table[i] << std::endl;
            } else {
                std::cout << i << "\t" << "Empty" << std::endl;
            }
        }
        std::cout << "Size: " << size << ", Elements: " << count << ", Load Factor: " << (double)count/size << std::endl;
    }
};

int main() {
    HashTable ht;
    int keys[] = {10, 25, 35, 45, 55, 65, 75};
    int n = sizeof(keys) / sizeof(keys[0]);

    std::cout << "Inserting keys: ";
    for (int i = 0; i < n; i++) {
        std::cout << keys[i] << " ";
    }
    std::cout << std::endl << std::endl;

    for (int i = 0; i < n; i++) {
        ht.insert(keys[i]);
    }

    ht.display();

    return 0;
}