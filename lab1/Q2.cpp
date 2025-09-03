#include <iostream>
using namespace std;

//============================================================================================================//
// class MovieTicket
class MovieTicket {
public:
    // DATA ATTRIBUTES
    static int seatId;
    char* movieName;
    int seatNumber;

    // METHODS
    void display() {
        cout << "Seat " << seatNumber << " | Movie: " << movieName << endl;
    }

    // Method to change movie name
    void changeMovieName(const char* newName) {
        delete[] movieName;  
        int length = 0;
        while (newName[length] != '\0') {
            length++;
        }
        movieName = new char[length + 1];
        for (int i = 0; i < length; i++) {
            movieName[i] = newName[i];
        }
        movieName[length] = '\0';
    }

    // Constructor
    MovieTicket(int size) {
        MovieTicket::seatId += 1;
        this->seatNumber = seatId;
        movieName = new char[size + 1];
        for (int i = 0; i < size; i++) {
            cout << "Enter the " << i + 1 << "th letter of movie name out of " << size << " letters." << endl;
            cin >> movieName[i];
        }
        movieName[size] = '\0';
    }

    // Copy Constructor
    MovieTicket(const MovieTicket& other) {
        int lengthOfMovieName = 0;
        while (other.movieName[lengthOfMovieName] != '\0') {
            lengthOfMovieName++;
        }
        MovieTicket::seatId += 1;
        this->seatNumber = seatId;
        this->movieName = new char[lengthOfMovieName + 1];
        for (int j = 0; j < lengthOfMovieName; j++) {
            this->movieName[j] = other.movieName[j];
        }
        this->movieName[lengthOfMovieName] = '\0';
    }

    // Copy Assignment Operator
    MovieTicket& operator=(const MovieTicket& other) {
        if (this != &other) {
            delete[] this->movieName;  

            int lengthOfMovieName = 0;
            while (other.movieName[lengthOfMovieName] != '\0') {
                lengthOfMovieName++;
            }

            MovieTicket::seatId += 1;
            this->seatNumber = seatId;
            this->movieName = new char[lengthOfMovieName + 1];
            for (int j = 0; j < lengthOfMovieName; j++) {
                this->movieName[j] = other.movieName[j];
            }
            this->movieName[lengthOfMovieName] = '\0';
        }
        return *this;
    }

    // Destructor
    ~MovieTicket() {
        delete[] movieName;
    }
};

int MovieTicket::seatId = 0;
//============================================================================================================//
int main() {
    MovieTicket ticket1(3);  
    MovieTicket ticket2(ticket1);  
    MovieTicket ticket3(4);  
    ticket3 = ticket1;        

    cout << "\n=== Before changing movie name ===\n";
    ticket1.display();
    ticket2.display();
    ticket3.display();

    // Change movie name of copy -> (ticket2)
    ticket2.changeMovieName("XYZ");

    cout << "\n=== After changing ticket2 movie name ===\n";
    ticket1.display();  // should remain unchanged
    ticket2.display();  // should now show the updated name

    return 0;
}
//============================================================================================================//
