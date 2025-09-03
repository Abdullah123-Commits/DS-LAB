#include <iostream>
#include <cstring>
using namespace std;

class Teacher {
public:
    char* name;
    char* subject;
    int yearsOfExperience;

    // Constructor
    Teacher(const char* tName, const char* tSubject, int exp) {
        name = new char[strlen(tName) + 1];
        strcpy(name, tName);

        subject = new char[strlen(tSubject) + 1];
        strcpy(subject, tSubject);

        yearsOfExperience = exp;
    }

    // Copy Constructor
    Teacher(const Teacher& other) {
        name = new char[strlen(other.name) + 1];
        strcpy(name, other.name);

        subject = new char[strlen(other.subject) + 1];
        strcpy(subject, other.subject);

        yearsOfExperience = other.yearsOfExperience;
    }

    // Copy Assignment Operator
    Teacher& operator=(const Teacher& other) {
        if (this != &other) {
            delete[] name;
            delete[] subject;

            name = new char[strlen(other.name) + 1];
            strcpy(name, other.name);

            subject = new char[strlen(other.subject) + 1];
            strcpy(subject, other.subject);

            yearsOfExperience = other.yearsOfExperience;
        }
        return *this;
    }

    // Destructor
    ~Teacher() {
        delete[] name;
        delete[] subject;
    }

    void display() const {
        cout << "Name: " << name << ", Subject: " << subject << ", Experience: " << yearsOfExperience << " years" << endl;
    }
};

int main() {
    
    Teacher t1("Anam Khan", "Math, Physics, Computer Science", 5);
    Teacher t2 = t1;                                                // copy constructor
    cout << "Before modification:\n";
    t1.display();
    t2.display();
    strcpy(t2.name, "Sara Ali");  // Modifying t2's name
    cout << "\nAfter modification:\n";
    t1.display();  // Still shold be => "Anam Khan"
    t2.display();  // should be => "Sara Ali"


    return 0;
}

