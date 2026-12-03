#include <iostream>
#include <sstream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in addr{}, senderAddr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (struct sockaddr*)&addr, sizeof(addr));
    cout << "One-Bit ARQ Receiver waiting on port 8080...\n";

    int expectedSeq = 0;
    bool droppedOnce = false;
    char buffer[1024];

    while (true) {
        int senderLen = sizeof(senderAddr);
        int bytes = recvfrom(sock, buffer, sizeof(buffer) - 1, 0, (struct sockaddr*)&senderAddr, &senderLen);
        if (bytes <= 0) continue;
        buffer[bytes] = '\0';

        string msg(buffer);
        if (msg == "END") break;

        int seq;
        string data;
        stringstream ss(msg);
        ss >> seq >> data;

        // Simulate one packet loss on seq 1 to demonstrate retransmission
        if (seq == 1 && !droppedOnce) {
            cout << "Simulated loss of " << data << " (seq " << seq << ")\n";
            droppedOnce = true;
            continue;
        }

        if (seq == expectedSeq) {
            cout << "Received: " << data << " (seq " << seq << ") -> Sending ACK " << seq << "\n";
            expectedSeq = 1 - expectedSeq;
        } else {
            cout << "Duplicate " << data << " -> Resending ACK " << seq << "\n";
        }

        string ack = to_string(seq);
        sendto(sock, ack.c_str(), ack.size(), 0, (struct sockaddr*)&senderAddr, senderLen);
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
