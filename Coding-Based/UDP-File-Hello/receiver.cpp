#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (struct sockaddr*)&addr, sizeof(addr));
    cout << "UDP Receiver waiting on port 8080...\n";

    char buffer[1024];

    // 1. Receive filename
    int nameLen = recvfrom(sock, buffer, sizeof(buffer) - 1, 0, NULL, NULL);
    buffer[nameLen] = '\0';
    string outName = "received_" + string(buffer);

    ofstream file(outName, ios::binary);

    // 2. Receive file chunks until 0-byte EOF packet
    while (true) {
        int bytes = recvfrom(sock, buffer, sizeof(buffer), 0, NULL, NULL);
        if (bytes <= 0) break;
        file.write(buffer, bytes);
    }

    cout << "Received '" << outName << "' successfully!\n";

    file.close();
    closesocket(sock);
    WSACleanup();
    return 0;
}
