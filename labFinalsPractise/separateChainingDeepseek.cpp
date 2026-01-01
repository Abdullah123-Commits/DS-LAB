#include <iostream>
#include <string>

struct Node {
    std::string key;
    int value; 
    Node* next;
    
    Node(std::string k, int v) : key(k), value(v), next(nullptr) {}
};

class HashMap {
private:
    static const int SIZE = 7; // Small prime size for better distribution
    Node* table[SIZE];
    
    int hash(std::string key) {
        int sum = 0;
        for (char c : key) {
            sum += c;
        }
        return sum % SIZE;
    }
    
public:
    HashMap() {
        for (int i = 0; i < SIZE; i++) {
            table[i] = nullptr;
        }
    }
    
    ~HashMap() {
        for (int i = 0; i < SIZE; i++) {
            Node* curr = table[i];
            while (curr != nullptr) {
                Node* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
    }
    
    void insert(std::string key, int value) {
        int index = hash(key);
        
        // Check if key already exists
        // [ head, head , head , head]
        // key = 2 
        // hashIdx = 2
        // head[2] = (5) , 7, 
        Node* curr = table[index];
        while (curr != nullptr) {
            if (curr->key == key) {
                curr->value = value; // Update
                return;
            }
            curr = curr->next;
        }
        
        // Insert new node at beginning of chain
        Node* newNode = new Node(key, value);
        newNode->next = table[index];
        table[index] = newNode;
    }
    
    int get(std::string key) {
        int index = hash(key);
        Node* curr = table[index];
        
        while (curr != nullptr) {
            if (curr->key == key) {
                return curr->value;
            }
            curr = curr->next;
        }
        return -1; // Not found
    }
    
    void remove(std::string key) {
        int index = hash(key);
        Node* curr = table[index];
        Node* prev = nullptr;
        
        while (curr != nullptr) {
            if (curr->key == key) {
                if (prev == nullptr) {
                    // Removing head of chain
                    table[index] = curr->next;
                } else {
                    prev->next = curr->next;
                }
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
    }
    
    void print() {
        for (int i = 0; i < SIZE; i++) {
            std::cout << "[" << i << "]: ";
            Node* curr = table[i];
            while (curr != nullptr) {
                std::cout << curr->key << ":" << curr->value << " -> ";
                curr = curr->next;
            }
            std::cout << "NULL" << std::endl;
        }
    }
};

int main() {
    HashMap map;
    
    // Demonstrate separate chaining
    map.insert("apple", 5);
    map.insert("banana", 7);
    map.insert("orange", 9);
    
    // This may cause a collision
    map.insert("apple", 10); // Update existing
    map.insert("grape", 3);
    
    std::cout << "Hash Table with Separate Chaining:\n";
    map.print();
    
    std::cout << "\nGetting values:\n";
    std::cout << "apple: " << map.get("apple") << std::endl;
    std::cout << "banana: " << map.get("banana") << std::endl;
    std::cout << "grapefruit: " << map.get("grapefruit") << std::endl;
    
    std::cout << "\nRemoving 'banana':\n";
    map.remove("banana");
    map.print();
    
    return 0;
}