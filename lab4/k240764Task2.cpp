#include <iostream>
using namespace std;

class AirlineSystem {
private:
    double* ticketPrices;
    int numberOfFlights;

public:
    // CONSTRUCTOR
    AirlineSystem(int size) : numberOfFlights(size) {
        ticketPrices = new double[numberOfFlights];
    }
    
    // DESTRUCTOR
    ~AirlineSystem() {
        delete[] ticketPrices;
    }
    
    int getNumberOfFlights() {
        return numberOfFlights;
    }
    
    // Function to set ticket prices
    void setTicketPrices(double prices[]) {
        for (int i = 0; i < numberOfFlights; i++) {
            ticketPrices[i] = prices[i];
        }
    }
    
    // COMB SORT IMPLEMENTATION (ascending order)
    void combSort() {
        int gap = numberOfFlights;
        bool swapped = true;
        
        // Continue sorting until gap is 1 and no swaps occurred
        while (gap != 1 || swapped) {
            // Calculate next gap using shrink factor of 1.3
            gap = (gap * 10) / 13;
            if (gap < 1) {
                gap = 1;
            }
            
            swapped = false;
            
            // Compare elements with current gap
            for (int i = 0; i < numberOfFlights - gap; i++) {
                if (ticketPrices[i] > ticketPrices[i + gap]) {
                    // Swap elements
                    double temp = ticketPrices[i];
                    ticketPrices[i] = ticketPrices[i + gap];
                    ticketPrices[i + gap] = temp;
                    swapped = true;
                }
            }
        }
    }
    
    // Display the cheapest 3 flights
    void displayCheapestFlights() {
        if (numberOfFlights == 0) {
            cout << "No flights available!" << endl;
            return;
        }
        
        cout << "Cheapest 3 flights:" << endl;
        int displayCount = min(3, numberOfFlights);
        
        for (int i = 0; i < displayCount; i++) {
            cout << (i + 1) << ". $" << ticketPrices[i] << endl;
        }
    }
    
    // Function to display all ticket prices
    void displayAllPrices() {
        cout << "All Ticket Prices: ";
        for (int i = 0; i < numberOfFlights; i++) {
            cout << "$" << ticketPrices[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    // Sample flight ticket prices
    double prices[] = {299.99, 150.50, 89.99, 450.75, 199.99, 120.00, 89.99, 350.25, 175.50, 99.99};
    int size = sizeof(prices) / sizeof(prices[0]);
    
    AirlineSystem airline(size);
    airline.setTicketPrices(prices);
    
    cout << "Original ticket prices: ";
    airline.displayAllPrices();
    
    // Sort using Comb Sort
    airline.combSort();
    cout << "Sorted ticket prices (lowest to highest): ";
    airline.displayAllPrices();
    
    // Display cheapest 3 flights
    airline.displayCheapestFlights();
    
    return 0;
}
