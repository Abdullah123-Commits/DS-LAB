#include <iostream>
using namespace std;

// ================================= CLASS TRANSACTION =================================//
class Transaction {
public:
    int id;
    double amount;
    std::string date;
    std::string description;

    static int nextID;

    Transaction(double a, std::string d, std::string desc)
        : id(nextID++), amount(a), date(d), description(desc) {}
};

int Transaction::nextID = 0;

// ============================ END OF TRANSACTION CLASS ================================//

// ============================== CLASS NODE ============================================//
class Node {
public:
    Transaction data;
    Node* next;
    Node* prev;

    Node(Transaction t) : data(t), next(NULL), prev(NULL) {}
};
// ============================ END OF CLASS NODE =======================================//

// ============================== CLASS TRANSACTION HISTORY =============================//
class TransactionHistoryDoubly {
public:
    Node* head;
    Node* tail;

    TransactionHistoryDoubly() : head(NULL), tail(NULL) {}

    ~TransactionHistoryDoubly() {
        Node* current = head;
        while (current != NULL) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        cout << "\nDestructor called. Memory cleaned up.\n";
    }

    void insertTransaction(double amount, string date, string description) {
        Transaction t(amount, date, description);
        Node* newNode = new Node(t);

        if (head == NULL) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    void traverseForward() {
        Node* current = head;
        cout << "\n--- Transaction History (Forward) ---\n";
        while (current != NULL) {
            displayTransaction(current->data);
            current = current->next;
        }
    }

    void traverseBackward() {
        Node* current = tail;
        cout << "\n--- Transaction History (Backward) ---\n";
        while (current != NULL) {
            displayTransaction(current->data);
            current = current->prev;
        }
    }

private:
    void displayTransaction(Transaction t) {
        cout << "ID: " << t.id << ", Amount: " << t.amount
             << ", Date: " << t.date << ", Description: " << t.description << endl;
    }
};
// ============================== END OF TRANSACTION DOUBLY =============================//

int main() {
    TransactionHistoryDoubly history;

    // Insert sample transactions
    history.insertTransaction(2500.50, "2025-09-01", "Laptop Purchase");
    history.insertTransaction(150.75, "2025-09-03", "Groceries");
    history.insertTransaction(900, "2025-09-05", "Gym Fee");

    // Traverse forward
    history.traverseForward();

    // Traverse backward
    history.traverseBackward();

    // Destructor will be called automatically when 'history' goes out of scope
    return 0;
}

