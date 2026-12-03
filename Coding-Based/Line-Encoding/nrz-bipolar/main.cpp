#include <iostream>
#include <string>
using namespace std;

int main() {
    string bits;
    cout << "Enter binary data (e.g. 1011001): ";
    cin >> bits;

    cout << "\nNRZ (1 -> +V, 0 -> -V):\n";
    for (char b : bits) {
        cout << (b == '1' ? "+V " : "-V ");
    }

    cout << "\n\nNRZ Inverted (1 -> invert, 0 -> no change):\n";
    int level = 1; // Initial level +V
    for (char b : bits) {
        if (b == '1') level = -level;
        cout << (level == 1 ? "+V " : "-V ");
    }

    cout << "\n\nBipolar AMI (0 -> 0, 1 -> alternating +V/-V):\n";
    int pulse = 1;
    for (char b : bits) {
        if (b == '0') {
            cout << " 0 ";
        } else {
            cout << (pulse == 1 ? "+V " : "-V ");
            pulse = -pulse;
        }
    }

    cout << endl;
    return 0;
}
