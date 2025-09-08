                //Write a C++ program to manage a queue of customers waiting for tickets. The program should
                //insert VIP customers at the beginning and remove customers when they buy tickets.
//======================================================================================================//
#include <iostream>
using namespace std;

class Node {
   public:
    // ATTRIBUTES
    string customerName;
    string customerId;
    bool vip;
    Node* next;

    // METHODS
    // constructor
        
    Node(string name, string id, bool vip) {
        this->customerName = name;
        this->customerId = id;
        this->vip=vip;
        this->next = NULL;
    }
   // default constructor
   Node () {
       this->customerName = "";
       this->customerId = "";
       this->vip = false;
       this->next = NULL; 
   }  
   
   
};
// =================================== END OF CLASS NODE =================================================//

class Singly {
    public:
        // ATTRIBUTES
        Node* head;
        
        // METHODS
        // constructor
        Singly() {
            this->head = NULL;
        }
        
        // add functionality to add a customer
        void addCustomerToSingly(string name, string id, bool vip) {
            Node* newCustomer = new Node(name, id, vip);
           // if vip then the customer is to be added to the head of the list
            if (head == NULL) {
                // means the list is empty & the customer to be added is the first one in the list
               head = newCustomer; 
               head->next = NULL;
            } else {
                // means that the list is not empty and we need to check the vip data attribute of the node in order to assign it in the singly
                if (newCustomer->vip) {
                   newCustomer->next = head;
                   head = newCustomer; 
                } else {
                    // means that the new custoemr to be added in the list is not high priority so we add it in the last.
                    // so in order to add him/her in the last i need to traverse the whole singly.
                    Node* temp=head;
                    while (temp->next != NULL) {
                        temp = temp->next;
                    }  
                    // now i reached the end of list singly so i am adding new customer here
                    temp->next = newCustomer;
                    newCustomer->next = NULL; 
                    
                  } 
              } 
        }
       // function to delete / remove the custoemr when he is done
       void deleteCustomerFromSingly (string _customerId) {
           // first we can directly check if the customer to be deleted is present at the head of Singly
           if (head->customerId == _customerId) {
               Node *dustBin = head;
               head = head->next;
               delete dustBin;
               return;
           }
           // if the customer to be deleted is present other than head AND OTHER THAN * TAIL *
           Node *prev = head;
           Node *temp = head;
           while (temp->next != NULL) {
               if (temp->customerId == _customerId) {
                   cout << "Customer with " << _customerId << " is being deleted." << endl;
                   prev->next = temp->next;
                   delete temp;
                   return;
               }
               prev = temp;
               temp = temp->next;
           }
           // tail ka case alag se handle karna hoga
           Node *current=head;
           Node *previous=head;
           while (current->next != NULL) {
               previous = current;
               current = current->next;
           }
           
           delete current;
           previous->next = NULL; 
           return;
       } 
    void Display() {
        Node *tmp = head;
        if (head == NULL) {
             cout << "list is currently empty" << endl;
             return;
        } 
        while (tmp != NULL) {
            cout << tmp->customerId << " | " << tmp->customerName << " => " ;   
            tmp = tmp->next;
        }
        cout << "null" << endl;

    }
};
// =================================== END OF CLASS SINGLY ============================================== //
int main () {
    string name = "Abdullah Muaz";
    string name2 = "rumaisa Abbasi";
    string id2 = "25K-0565";
    string name3 = "affan Abbasi";
    string id3 = "28K-0111";
    string id = "24P-0764";
    bool vip = true;
    bool novip = false;
    Singly s1;
    s1.Display();
    s1.addCustomerToSingly(name, id, vip);
    s1.Display(); 
    s1.addCustomerToSingly(name2, id2, novip);
    s1.Display();
    s1.addCustomerToSingly(name3, id3, vip);
    s1.Display();
    s1.deleteCustomerFromSingly(id3);
    s1.Display();
    return 0;
}
// ======================================================================================================//
