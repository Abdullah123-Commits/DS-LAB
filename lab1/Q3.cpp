/******************************************************************************

Q3. Create a C++ classInventory that stores a list of item prices using DMA. The size of the
inventory will be provided during object creation. Implement a deep copy constructor so that if
one inventory object is copied to another, changes in one will not affect the other. In your
program, create one inventory with some prices, copy it to another inventory, update a price in
the copied version, and display both to verify they are separate.

*******************************************************************************/
#include <iostream>
using namespace std;

// class Inventory {};
class Inventory {
    public: // for ease of use so no accessors and setters need to be made
    // DATA ATTRIBUTES
    int sizeOfList;
    double *priceList;
   
    // METHODS
   
    // constructor
    Inventory (int size) {
        this->sizeOfList = size;
        priceList = new double[sizeOfList];
        // input the price at eaach index of list
        for (int i=0; i<sizeOfList; i++) {
            cout << "Enter the price at " << i+1 << " index position of total (" << sizeOfList << " ) positions.\n";
            cin >> priceList[i];
        }
    }
   
    // display METHOD
    void printPriceList() {
        cout << endl;
        for (int i=0; i<this->sizeOfList; i++) {
            // cout << "Enter the price at " << i+1 << " index position of total (" << i+1 << " ) positions.\n";
            cout << priceList[i] << " , ";
    }
       
    }
    // DEEP COPY CONSTRUCTOR
    Inventory (const Inventory &other) {
        // delete[] priceList;              // trying to delete the unassigned mem causing segmentation error; 139
        this->sizeOfList = other.sizeOfList;
        this->priceList = new double[this->sizeOfList];
        // COPY OTHER OBJ'S ITEMS TO THIS CURRENT ONE
        for (int i=0; i < sizeOfList ; i++) {
            this->priceList[i] = other.priceList[i];
        }
       
    }
    // COPY ASSIGN OP
    Inventory& operator= (const Inventory &other) {
        if (this!=&other) {
            /// deleting the privoisly allocated memory & then assigning new one based on obj passed
            delete[] this->priceList;
            this->sizeOfList = other.sizeOfList;
            this->priceList = new double[this->sizeOfList];
            // COPY OTHER OBJ'S ITEMS TO THIS CURRENT ONE
            for (int i=0; i < sizeOfList ; i++) {
                this->priceList[i] = other.priceList[i];
            }
        } else {
            return *this;
        }
    }
    // DESTRUCTOR
    ~Inventory() {
        delete[] priceList;
    }
   
};

int main() {
    Inventory obj1(4); // FIRST OBJ
    obj1.printPriceList();
    Inventory obj2(obj1); // COPY CONSTRUCTOR
    obj2.printPriceList();
    // changing an index element on copied obj
    obj2.priceList[0] = 1000;
    obj2.printPriceList();
    obj1.printPriceList();
   

    return 0;
}
