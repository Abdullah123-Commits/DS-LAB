#include <iostream>
using namespace std;

// Tail recursive function for GCD
int gcd(int a, int b) {
    if (b == 0)
        return a;              // Base case
    return gcd(b, a % b);      // Tail recursion
}

int main() {
    int x, y;
    cout << "Enter two numbers: ";
    cin >> x >> y;

    cout << "GCD of " << x << " and " << y << " is " << gcd(x, y) << endl;
    return 0;
}

