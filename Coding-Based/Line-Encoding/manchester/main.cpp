#include <iostream>
#include <string>
using namespace std;

int main() {
    string bits;
    cout << "Enter binary data (e.g. 1011001): ";
    cin >> bits;

    cout << "\nManchester (0 -> +V|-V, 1 -> -V|+V):\n";
    for (char b : bits) {
        if (b == '0') {
            cout << "[+V -V] ";
        }
        else{
            cout << "[-V +V] ";
        }
    }

    cout << "\n\nDifferential Manchester (0 -> invert at start, 1 -> no invert at start):\n";
    int last = 1; // Initial previous level +V
    for (char b : bits) {
        int firstHalf = (b == '0') ? -last : last;
        int secondHalf = -firstHalf;
        cout << "[" << (firstHalf == 1 ? "+V" : "-V") << " "
             << (secondHalf == 1 ? "+V" : "-V") << "] ";
        last = secondHalf;
    }

    cout << endl;
    return 0;
}
