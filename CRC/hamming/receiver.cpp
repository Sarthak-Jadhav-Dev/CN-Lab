#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server_fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 5);
    cout << "Hamming Receiver waiting on port 8080...\n";

    int len = sizeof(addr);
    SOCKET client_fd = accept(server_fd, (struct sockaddr*)&addr, &len);

    char buffer[64] = {0};
    recv(client_fd, buffer, sizeof(buffer) - 1, 0);
    string codeword(buffer);
    cout << "Received Hamming Code: " << codeword << endl;

    int h[12] = {0};
    for (int j = 1; j <= 11; j++) h[j] = codeword[j - 1] - '0';

    int errPos = 0;
    for (int p : {1, 2, 4, 8}) {
        int parity = 0;
        for (int j = 1; j <= 11; j++) {
            if (j & p) parity ^= h[j];
        }
        if (parity != 0) errPos += p;
    }

    if (errPos == 0) {
        cout << "No error detected!\n";
    } else {
        cout << "Error detected at bit position: " << errPos << endl;
        h[errPos] ^= 1;
        cout << "Corrected Code:        ";
        for (int j = 1; j <= 11; j++) cout << h[j];
        cout << endl;
    }

    int dataPos[7] = {3, 5, 6, 7, 9, 10, 11};
    int ascii = 0;
    for (int i = 0; i < 7; i++) {
        ascii = (ascii << 1) | h[dataPos[i]];
    }
    cout << "Decoded ASCII Character: " << (char)ascii << endl;

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}
