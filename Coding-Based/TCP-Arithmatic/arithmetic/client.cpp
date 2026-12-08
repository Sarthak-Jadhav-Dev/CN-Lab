#include <iostream>
#include <winsock2.h>
using namespace std;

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

    double a = 0, b = 0, ans = 0;
    char op = '+';

    cout << "Enter expression (e.g. 10 + 5): ";
    cin >> a >> op >> b;

    send(sock, (char*)&a, sizeof(a), 0);
    send(sock, &op, sizeof(op), 0);
    send(sock, (char*)&b, sizeof(b), 0);

    recv(sock, (char*)&ans, sizeof(ans), 0);
    cout << "Result: " << ans << endl;

    closesocket(sock);
    WSACleanup();
    return 0;
}
