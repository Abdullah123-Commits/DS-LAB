#include <iostream>
using namespace std;

class HR_Manager {
private:
    double* employeeSalaries;
    int numberOfEmployes;

public:
    // CONSTRUCTOR
    HR_Manager(int size) : numberOfEmployes(size) {
        employeeSalaries = new double[numberOfEmployes];
    }
    
    // DESTRUCTOR
    ~HR_Manager() {
        delete[] employeeSalaries;
    }
    
    int getNumberOfEmployees() {
        return numberOfEmployes;
    }
    
    // Function to set salaries
    void setSalaries(double salaries[]) {
        for (int i = 0; i < numberOfEmployes; i++) {
            employeeSalaries[i] = salaries[i];
        }
    }
    
    // SELECTION SORT FOR DESCENDING ORDER
    void selectionSort() {
        for (int i = 0; i < numberOfEmployes - 1; i++) {
            int maxIndex = i;
            for (int j = i + 1; j < numberOfEmployes; j++) {
                // Find the maximum element for descending order
                if (employeeSalaries[j] > employeeSalaries[maxIndex]) {
                    maxIndex = j;
                }
            }
            // Swap the found maximum element with the element at index i
            if (maxIndex != i) {
                double temp = employeeSalaries[i];
                employeeSalaries[i] = employeeSalaries[maxIndex];
                employeeSalaries[maxIndex] = temp;
            }
        }
    }
    
    // LINEAR SEARCH WITH FIRST AND LAST OCCURRENCE
    void linearSearch(double targetSalary) {
        int* indices = new int[numberOfEmployes]; // Array to store indices
        int count = 0; // Count of occurrences
        
        // Find all occurrences
        for (int i = 0; i < numberOfEmployes; i++) {
            if (employeeSalaries[i] == targetSalary) {
                indices[count] = i;
                count++;
            }
        }
        
        // Display results
        if (count == 0) {
            cout << "Salary $" << targetSalary << " not found!" << endl;
        } else {
            int firstOccurrence = indices[0]; // First index (minimum)
            int lastOccurrence = indices[count - 1]; // Last index (maximum)
            
            cout << "Salary $" << targetSalary << " found " << count << " times:" << endl;
            cout << "First occurrence at index: " << firstOccurrence << endl;
            cout << "Last occurrence at index: " << lastOccurrence << endl;
        }
        
        delete[] indices;
    }
    
    // Function to display all salaries
    void displaySalaries() {
        cout << "Employee Salaries: ";
        for (int i = 0; i < numberOfEmployes; i++) {
            cout << employeeSalaries[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    // Sample data
    double salaries[] = {50000, 60000, 45000, 60000, 55000, 60000, 48000};
    int size = sizeof(salaries) / sizeof(salaries[0]);
    
    HR_Manager hr(size);
    hr.setSalaries(salaries);
    
    cout << "Original salaries: ";
    hr.displaySalaries();
    
    // Sort in descending order
    hr.selectionSort();
    cout << "Sorted (descending): ";
    hr.displaySalaries();
    
    // Search for a salary
    double target = 60000;
    hr.linearSearch(target);
    
    return 0;
}
