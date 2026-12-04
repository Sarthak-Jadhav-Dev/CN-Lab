
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
    // Set 2 second timeout
    DWORD timeout = 2000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,(char*)&timeout, sizeof(timeout));

    // Receiver address
    sockaddr_in receiver{};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(8080);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    int totalFrames = 5;
    int seq = 0;
    for (int i = 0; i < totalFrames; ) {
        // Create and send frame
        string frame = to_string(seq) + " Frame_" + to_string(i);
        cout << "Sending: " << frame << endl;
        sendto(sock, frame.c_str(), frame.size(), 0,(sockaddr*)&receiver, sizeof(receiver));
        // Wait for ACK
        char ack[10] = {0};
        int n = recvfrom(sock, ack, sizeof(ack) - 1, 0, NULL, NULL);
        if (n > 0 && stoi(ack) == seq) {
            cout << "ACK Received: " << seq << endl;
            seq = 1 - seq;  // Change sequence number from 0 to 1 and 1 to 0 as we can use inyl i bit
            i++;            // Move to next frame
        }
        else {
            cout << "ACK not received! Resending frame...\n";
        }
    }
    cout << "\nAll frames sent successfully!";
    closesocket(sock);
    WSACleanup();
    return 0;
}
