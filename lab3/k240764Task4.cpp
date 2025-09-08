//                      Q4. Write a C++ program to keep track of a customer’s transactions. The program should allow the
//                      user to traverse forward and backward to view transaction history.

#include <iostream>
using namespace std;

// ================================= CLASS TRANSACTION =================================//
class Transaction {
public:
    int id;
    double amount;
    std::string date;
    std::string description;

    // Static member to keep track of the last assigned ID
    static int nextID;

    // Constructor automatically assigns a unique ID
    Transaction(double a, std::string d, std::string desc)
        : id(nextID++), amount(a), date(d), description(desc) {}
};

// Initialize the static member outside the class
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
   // constructor
   TransactionHistoryDoubly () {
       this->head = NULL;
       this->tail = NULL; 
   } 
};
// ============================== END OF TRANSACTION DOUBLY =============================//
int main() {
    return 0;
}
