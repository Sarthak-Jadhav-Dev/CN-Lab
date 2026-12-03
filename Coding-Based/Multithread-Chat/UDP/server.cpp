#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

DWORD WINAPI receiveMessages(LPVOID param) {
    SOCKET sock = *(SOCKET*)param;
    char buffer[1024];
    while (true) {
        int bytes = recvfrom(sock, buffer, sizeof(buffer) - 1, 0, NULL, NULL);
        if (bytes > 0) {
            buffer[bytes] = '\0';
            cout << "\nPeer: " << buffer << "\nYou: ";
            cout.flush();
        }
    }
    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in myAddr{}, peerAddr{};
    myAddr.sin_family = AF_INET;
    myAddr.sin_port = htons(8080);
    myAddr.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (struct sockaddr*)&myAddr, sizeof(myAddr));

    peerAddr.sin_family = AF_INET;
    peerAddr.sin_port = htons(8081);
    peerAddr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Change IP for another peer

    cout << "UDP Peer 1 ready (listening on 8080, sending to 8081). Type 'exit' to quit.\n";

    CreateThread(NULL, 0, receiveMessages, &sock, 0, NULL);

    string msg;
    while (true) {
        cout << "You: ";
        getline(cin, msg);
        if (msg == "exit") break;
        sendto(sock, msg.c_str(), msg.size(), 0, (struct sockaddr*)&peerAddr, sizeof(peerAddr));
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
