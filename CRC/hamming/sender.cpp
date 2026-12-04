#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1"); // Change IP for another peer

    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        cout << "Connection failed\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    char ch;
    cout << "Enter an ASCII character (e.g. A): ";
    cin >> ch;

    int h[12] = {0};
    int ascii = (int)ch & 0x7F; // 7-bit ASCII
    int dataPos[7] = {3, 5, 6, 7, 9, 10, 11};
    for (int i = 0; i < 7; i++) {//
        h[dataPos[6 - i]] = (ascii >> i) & 1; //exctract one bit at lsb(so used >>) and place it at that index
        //eg i = 0: (65 >> 0) & 1 = 1 → h[dataPos[6]] = h[11] = 1
    }

    // Calculate even parity bits at positions 1, 2, 4, 8
    for (int p : {1, 2, 4, 8}) {
        int parity = 0;
        for (int j = 1; j <= 11; j++) {
            if ((j & p) && j != p){
                parity ^= h[j];
            }
            //parity ^= h[j] this deos the xor of those
        }
        h[p] = parity;
    }

    string codeword = "";
    for (int j = 1; j <= 11; j++) codeword += to_string(h[j]);
    cout << "Encoded 11-bit Hamming Code: " << codeword << endl;

    int flip;
    cout << "Flip a bit position to simulate error (1-11, or 0 for none): ";
    cin >> flip;
    if (flip >= 1 && flip <= 11) {
        codeword[flip - 1] = (codeword[flip - 1] == '0') ? '1' : '0';
        cout << "Transmitted (with error):    " << codeword << endl;
    }

    send(sock, codeword.c_str(), codeword.size(), 0);

    closesocket(sock);
    WSACleanup();
    return 0;
}
