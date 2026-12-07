#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
    // Receiver address
    sockaddr_in addr{}, sender{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;
    bind(sock, (sockaddr*)&addr, sizeof(addr));
    cout << "Receiver waiting for frames...\n";.\
    int expectedSeq = 0;
    char buffer[1024];
    while (true) {
        // Receive frame
        int senderLen = sizeof(sender);
        int n = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,(sockaddr*)&sender, &senderLen);
        if (n <= 0)
            continue;
        buffer[n] = '\0';
        string msg(buffer);
        // Check for end message
        if (msg == "END")
            break;
        // Extract sequence number and frame data
        int seq;
        string data;
        sscanf(msg.c_str(), "%d %s", &seq, buffer);
        data = buffer;
        if (seq == expectedSeq) {
            cout << "Received: " << data << endl;
            // Send ACK
            string ack = to_string(seq);
            sendto(sock, ack.c_str(), ack.size(), 0,(sockaddr*)&sender, senderLen);
            expectedSeq = 1 - expectedSeq;//here we do 1- as we toggle from 0 to 1 and 1 to 0 at every change, as we can use only 1 bit in arq
        }
        else {
            cout << "Duplicate frame received: " << data << endl;
            // Resend previous ACK
            string ack = to_string(1 - expectedSeq);
            sendto(sock, ack.c_str(), ack.size(), 0,(sockaddr*)&sender, senderLen);
        }
    }

    cout << "Communication ended.\n";

    closesocket(sock);
    WSACleanup();

    return 0;
}
