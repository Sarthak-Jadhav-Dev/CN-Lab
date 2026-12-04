#include <iostream>
#include <string>
#include <algorithm>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
    DWORD timeout = 1500;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));

    struct sockaddr_in receiver{};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(8080);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1"); // Change IP for another peer

    int totalFrames = 6, windowSize = 3, base = 0;

    while (base < totalFrames) {
        int end = min(base + windowSize - 1, totalFrames - 1);
        for (int i = base; i <= end; i++) {
            string frame = to_string(i) + " Frame_" + to_string(i);
            cout << "Sending: " << frame << endl;
            sendto(sock, frame.c_str(), frame.size(), 0, (struct sockaddr*)&receiver, sizeof(receiver));
            Sleep(50);
        }

        while (base <= end) {
            char ack[64];
            int bytes = recvfrom(sock, ack, sizeof(ack) - 1, 0, NULL, NULL);//bytes stores the length fo receivered data
            if(bytes>0){//so if bytes is greater than 0 then we have got something
                ack[bytes] = '\0';
                int nextExpected = stoi(string(ack));
                cout << "Received Cumulative ACK for next frame: " << nextExpected << endl;
                if (nextExpected > base) base = nextExpected;
            }else{
                cout << "Timeout! Go-Back-N retransmitting from frame " << base << "...\n\n";
                break;
            }
        }
    }

    string endMsg = "END";
    sendto(sock, endMsg.c_str(), endMsg.size(), 0, (struct sockaddr*)&receiver, sizeof(receiver));

    closesocket(sock);
    WSACleanup();
    return 0;
}
