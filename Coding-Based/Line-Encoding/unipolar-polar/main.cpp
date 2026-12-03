#include <iostream>
#include <string>
using namespace std;

int main() {
    string bits;
    cout << "Enter binary data (e.g. 1011001): ";
    cin >> bits;

    cout << "\nUnipolar NRZ (1 -> +V, 0 -> 0):\n";
    for (char b : bits) {
        cout << (b == '1' ? "+V " : " 0 ");
    }

    cout << "\n\nPolar NRZ (1 -> +V, 0 -> -V):\n";
    for (char b : bits) {
        cout << (b == '1' ? "+V " : "-V ");
    }

    cout << endl;
    return 0;
}
