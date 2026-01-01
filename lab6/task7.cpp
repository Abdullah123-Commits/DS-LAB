#include <iostream>
using namespace std;

class Node {
    public:
        Node () {
           
        }
        // Constructor
        Node (int value) {
            this->data = value;
            this->next = NULL;
        }
        int data;
        Node *next;
    // OP overload
    Node& operator = (Node* obj)  {
        this->data = obj->data;
        return *this;
    } 

};

class List {
    public:
        Node *head;
        // constructor
        List () {
            this->head = NULL;
        }
        // push (insert at tail)
        void Push(int value) {
            Node* newData = new Node(value);
            // check if the list is empty initially so head is the tail in this case
            if (head == NULL) {
                head = newData;
            } else {
                // means the list is not empty initially and first we have to reach the tail and then insert the element
                Node *temp = head;
                while (temp->next != NULL) {
                    temp = temp->next;
                }
                temp->next = newData;
            }
            
            
        }

        // print funciton
        void PrintList () {
            Node *temp = head;
            while (temp != NULL) {
                    cout << temp->data << "->";
                    temp = temp->next;
                }
                cout << "NULL";
        }
        // sublist function
        void subDivider(int key, List ptr1, List ptr2) {
            // making two sub lists 
            
            // now compare each node in the original list with key if it is smallerthan key then put in sublist one else put it sublist two
            Node *temporary = head;
            int myTemp;
            while (temporary != NULL) 
            {
                myTemp = temporary->data;
                if (myTemp >= key) {
                    ptr1.Push(myTemp);
                }
                else {
                    ptr2.Push(myTemp);
                }
                temporary = temporary->next;
            }
            ptr1.PrintList();
            ptr2.PrintList();

           
            // Node *arr = new Node[2];
            // arr[0] = sublist1->head;
            // arr[1] = sublist2->head;
            // return arr;
            
        }
       

        
};

 // head se print karo
        void PrintFromHead(Node *head) {
            Node *tmp = head;
            while (tmp != NULL) {
                cout << tmp->data << "->";
                tmp = tmp->next;
            }
            cout << "NULL";
        }


int main() {
    List myList;
    myList.Push(1);
    myList.Push(2);
    myList.Push(3);
    myList.Push(10);
    myList.Push(9);
    myList.Push(8);
    myList.Push(7);
    myList.Push(6);
    List sublist1;
    List sublist2;
    
    // Node* ptr = new Node[2];
    myList.subDivider(6,sublist1, sublist2);
    // sublist1->PrintList();
    // sublist2->PrintList();
    // PrintFromHead(ptr);
    

    myList.PrintList();
    
    return 0;
}
