#include <iostream>
using namespace std;

// Node structure for linked list
struct Node {
    double salary;
    Node* next;
    
    Node(double sal) : salary(sal), next(nullptr) {}
};

// Linked list class
class EmployeeSalaryList {
private:
    Node* head;
    
public:
    EmployeeSalaryList() : head(nullptr) {}
    
    // Add salary to the end of the list
    void addSalary(double salary) {
        Node* newNode = new Node(salary);
        
        if (head == nullptr) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }
    
    // Display the list
    void display(const string& title) {
        cout << title << ":\n";
        cout << "----------------------------------------\n";
        
        Node* temp = head;
        int count = 1;
        
        while (temp != nullptr) {
            cout << "Employee " << count++ << ": $" << temp->salary << endl;
            temp = temp->next;
        }
        cout << "----------------------------------------\n\n";
    }
    
    // Selection Sort implementation for linked list
    void selectionSort() {
        if (head == nullptr || head->next == nullptr) {
            return; // Empty list or single element
        }
        
        Node* current = head;
        
        while (current->next != nullptr) {
            Node* minNode = current;
            Node* temp = current->next;
            
            // Find the minimum element in the remaining list
            while (temp != nullptr) {
                if (temp->salary < minNode->salary) {
                    minNode = temp;
                }
                temp = temp->next;
            }
            
            // Swap the found minimum element with the current element
            if (minNode != current) {
                double tempSalary = current->salary;
                current->salary = minNode->salary;
                minNode->salary = tempSalary;
            }
            
            current = current->next;
        }
    }
    
    // Destructor to free memory
    ~EmployeeSalaryList() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
    }
};

int main() {
    EmployeeSalaryList salaryList;
    
    // Add some sample employee salaries
    salaryList.addSalary(45000.50);
    salaryList.addSalary(32000.75);
    salaryList.addSalary(55000.25);
    salaryList.addSalary(28000.00);
    salaryList.addSalary(49000.80);
    salaryList.addSalary(38000.40);
    salaryList.addSalary(42000.60);
    
    // Display unsorted list
    salaryList.display("UNSORTED SALARY LIST");
    
    // Sort the list using selection sort
    salaryList.selectionSort();
    
    // Display sorted list
    salaryList.display("SORTED SALARY LIST (Ascending Order)");
    
    return 0;
}
