#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

DWORD WINAPI receiveMessages(LPVOID param) {
    SOCKET sock = *(SOCKET*)param;
    char buffer[1024];
    while (true) {
        int bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0) {
            cout << "\nPeer disconnected.\n";
            exit(0);
        }
        buffer[bytes] = '\0';
        cout << "\nPeer: " << buffer << "\nYou: ";
        cout.flush();
    }
    return 0;
}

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

    cout << "Connected to TCP Chat Server! Type 'exit' to quit.\n";

    CreateThread(NULL, 0, receiveMessages, &sock, 0, NULL);

    string msg;
    while (true) {
        cout << "You: ";
        getline(cin, msg);
        if (msg == "exit") break;
        send(sock, msg.c_str(), msg.size(), 0);
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
