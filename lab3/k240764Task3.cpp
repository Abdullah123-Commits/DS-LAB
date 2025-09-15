// Write a C++ program using a circular linked list to manage reserved seats in a train coach.
// The program should traverse the list circularly to check seat availability.

#include <iostream>
#include <string>
using namespace std;

// ========================== Node Class for Circular Linked List ========================== //
class CLLNode {
public:
    string seat_status;  // "available" or "reserved"
    CLLNode* next;

    // Default constructor
    CLLNode() {
        next = NULL;
    }

    // Parameterized constructor
    CLLNode(string s, CLLNode* ptr = NULL) {
        seat_status = s;
        next = ptr;
    }
};

// ========================== Train Coach Class ========================== //
class Train_coach {
public:
    CLLNode* head;
    CLLNode* tail;

    // Constructor initializes empty list
    Train_coach() {
        head = NULL;
        tail = NULL;
    }

    // Destructor (currently empty — could be extended to free memory)
    ~Train_coach() {}

    // Adds a new seat to the circular linked list
    void add_seat(string status) {
        CLLNode* n = new CLLNode(status);
        if (head == NULL) {
            // First seat — initialize circular link
            head = n;
            tail = n;
            n->next = head;
        } else {
            // Append to end and maintain circularity
            tail->next = n;
            tail = n;
            tail->next = head;
        }
    }

    // Displays all seat statuses in circular fashion
    void display_seats() {
        if (head == NULL) {
            cout << "No seats available.\n";
            return;
        }
        CLLNode* temp = head;
        do {
            cout << temp->seat_status << " -> ";
            temp = temp->next;
        } while (temp != head);
        cout << "(back to head)\n";
    }

    // Checks if any seat is available
    void check_availability() {
        if (head == NULL) {
            cout << "No seats available.\n";
            return;
        }
        CLLNode* temp = head;
        bool is_available = false;
        do {
            if (temp->seat_status == "available") {
                is_available = true;
                break;
            }
            temp = temp->next;
        } while (temp != head);

        if (is_available) {
            cout << "Seat is available.\n";
        } else {
            cout << "Seat not available.\n";
        }
    }

    // Reserves the first available seat found during circular traversal
    void reserve_seat() {
        if (head == NULL) {
            cout << "No seats available to reserve.\n";
            return;
        }
        CLLNode* temp = head;
        do {
            if (temp->seat_status == "available") {
                temp->seat_status = "reserved";
                cout << "Seat reserved successfully.\n";
                return;
            }
            temp = temp->next;
        } while (temp != head);

        cout << "No available seats to reserve.\n";
    }
};

// ========================== Main Function to Test ========================== //
int main() {
    Train_coach tc;

    // Adding seats with mixed status
    tc.add_seat("available");
    tc.add_seat("reserved");
    tc.add_seat("available");
    tc.add_seat("reserved");
    tc.add_seat("available");

    // Display initial seat statuses
    tc.display_seats();

    // Check availability and reserve a seat
    tc.check_availability();
    tc.reserve_seat();

    // Display updated seat statuses
    tc.display_seats();
    tc.check_availability();

    return 0;
}

