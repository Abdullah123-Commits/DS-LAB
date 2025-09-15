/*
    Write a C++ program using a doubly linked list to manage a web browser’s history. The
    program should insert new websites visited, move backward to go to the previous page and move
    forward to revisit a page. Add function to search for a website in history.
*/ 
//==============================================================================================================================//
#include <iostream>
using namespace std;
//==============================================================================================================================//
class Node {
    public:
    string website;
    string url;
    Node* prev;
    Node* next;

    // Constructor
    Node(string site, string url) {
        website = site;
        this->url = url;
        prev = NULL;
        next = NULL;
    }
};
//==============================================================================================================================//
class DoublyBrowserHistory {
    public:
    // DATA MEMBERS
    Node* head;     
    Node* current;  
    // methods
    // CONSTRUCTOR
    DoublyBrowserHistory() {
        this->head = NULL;
        this->current = NULL;
    }              
    // destructor
    ~DoublyBrowserHistory() {
        Node* temp = head;
        while (temp != NULL) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        } 
        cout << "Memory has been cleaned up by destructor" << endl;
    }
    // visit a website 
    void visitSite(string siteName, string URL) {
        Node* newEntry = new Node(siteName, URL);
        // if the list / history is already empty then the info is added to the head & current = head as well.
        if (head == NULL) {
            head = newEntry;
            current = newEntry;
            return;
        }
        // if the list is not empty then the new info is to be added after the current.
        current->next = newEntry;
        newEntry->prev = current;
        current = newEntry;
    }
    // move forward
    void moveForward () {
        // user can only move forward if there exists any site's info in forward dirction menaing NULL not reached.
        if (current->next != NULL) {
            current = current->next;
            cout << "You are at site " << current->website << endl;
        }
        // alerting the user 
        if (current->next == NULL) cout << "There is no history forward" << endl;
    }
    //move backward
    void moveBackward () {
        // user can only move backward if there exists any site's info in backward dirction menaing NULL not reached.
        if (current->prev != NULL) {
            current = current->prev;
            cout << "\nYou are at site " << current->website << endl;
        }
        // alerting the user 
        if (current->prev == NULL) cout << "There is no history backward" << endl;
 
    }
    // Searhing functinality with in history
    bool searchForSite (string URL) {
        Node *temporary = head;
        while (temporary != NULL) {
            // searching 
            if (temporary->url == URL) {
                // site found
                cout << "The site you are looking for is found in your history" << endl;
                return true;
            }
            temporary = temporary->next;
        } 
        cout << "The site was not found in your history." << endl;
        return false;
    }
    // display 
    void printHistory() {
        Node *temporary = head;
        while (temporary != NULL) {
            cout << temporary->website << " | " << temporary->url << " => " ;
            temporary = temporary->next;
        }
        cout << "NULL REACHED" << endl;
    }

};
//==============================================================================================================================//
int main () {
    DoublyBrowserHistory bh;
    bh.visitSite("Google", "https://www.google.com");
    bh.visitSite("YouTube", "https://www.youtube.com");
    bh.visitSite("GitHub", "https://www.github.com");

    cout << "Browsing History:\n";
    bh.printHistory();
    bh.moveBackward();
    bh.searchForSite("https://www.google.com");
    return 0;
}
//==============================================================================================================================//
