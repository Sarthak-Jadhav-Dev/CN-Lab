#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock;
    struct sockaddr_in server{};
    char buffer[1024] = {0};

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1"); // Change IP for another peer

    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        cout << "Connection failed\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    string func;
    double deg;
    cout << "Enter function and angle in degrees (e.g. sin 30): ";
    cin >> func >> deg;

    string msg = func + " " + to_string(deg);
    send(sock, msg.c_str(), msg.size(), 0);

    recv(sock, buffer, sizeof(buffer), 0);
    cout << "Result: " << buffer << endl;

    closesocket(sock);
    WSACleanup();
    return 0;
}
