#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
    DWORD timeout = 2000; // 2 second timeout
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));

    struct sockaddr_in receiver{};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(8080);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1"); // Change IP for another peer

    int totalFrames = 5;
    int seq = 0;

    for (int i = 0; i < totalFrames; ) {
        string frame = to_string(seq) + " Frame_" + to_string(i);
        cout << "Sending: " << frame << endl;
        sendto(sock, frame.c_str(), frame.size(), 0, (struct sockaddr*)&receiver, sizeof(receiver));

        char ack[64];
        int bytes = recvfrom(sock, ack, sizeof(ack) - 1, 0, NULL, NULL);
        if (bytes > 0) {
            ack[bytes] = '\0';
            int ackSeq = stoi(string(ack));
            if (ackSeq == seq) {
                cout << "Received ACK " << ackSeq << "\n\n";
                seq = 1 - seq; // Toggle 0 <-> 1
                i++;
                continue;
            }
        }
        cout << "Timeout! Retransmitting frame " << i << "...\n";
    }

    string endMsg = "END";
    sendto(sock, endMsg.c_str(), endMsg.size(), 0, (struct sockaddr*)&receiver, sizeof(receiver));

    closesocket(sock);
    WSACleanup();
    return 0;
}
