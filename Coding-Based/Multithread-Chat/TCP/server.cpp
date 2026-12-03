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

    SOCKET server_fd, client_fd;
    struct sockaddr_in address{};

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 5);

    cout << "TCP Chat Server waiting on port 8080...\n";

    int len = sizeof(address);
    client_fd = accept(server_fd, (struct sockaddr*)&address, &len);
    cout << "Peer connected! Type 'exit' to quit.\n";

    CreateThread(NULL, 0, receiveMessages, &client_fd, 0, NULL);

    string msg;
    while (true) {
        cout << "You: ";
        getline(cin, msg);
        if (msg == "exit") break;
        send(client_fd, msg.c_str(), msg.size(), 0);
    }

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}
