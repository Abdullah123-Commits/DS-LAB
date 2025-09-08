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
    Node* prev;
    Node* next;

    // Constructor
    Node(string site) {
        website = site;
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
    DoublyBrowserHistory() {
        this->head = NULL;
        this->current = head;
    }              
    ~DoublyBrowserHistory() {
        
    }

    void visitWebsite(string url) {
        Node* newSite = new Node(url);
        // when ever the user visits a site so it is added to the head of the list
        if (this->head == NULL) {
            // MEANS THAT THE LIST IS EMPTY AT THE MOMENT AND I CAN SIMPLLY ADD THE SITE URL TO THE HEAD.
            head = newSite;
            current = newSite;
            newSite->prev = NULL;
            newSite->next = NULL; 
        } else {
            // body of else; else means that list is not empty and the new object will be added to the head
            // of thelist and its ->next will point to the already added prior to it head so called  
            newSite->next = head;
            newSite->prev = NULL;
            head = newSite;
            current = newSite; 
        }
        
    }
    void goBack();                       // Move back
    void goForward();                    // Move forward
    void search(std::string url);        // Search for a website
    void displayHistory();               // (Optional) Show all history
    void displayCurrent(); 
};
//==============================================================================================================================//
int main () {
    return 0;
}
//==============================================================================================================================//
