#include <iostream>
#include <winsock2.h>
using namespace std;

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

    cout << "Arithmetic Server waiting...\n";

    int len = sizeof(address);
    client_fd = accept(server_fd, (struct sockaddr*)&address, &len);

    double a = 0, b = 0, ans = 0;
    char op = '+';

    recv(client_fd, (char*)&a, sizeof(a), 0);
    recv(client_fd, &op, sizeof(op), 0);
    recv(client_fd, (char*)&b, sizeof(b), 0);
    cout << "Received: " << a << " " << op << " " << b << endl;

    if (op == '+') ans = a + b;
    else if (op == '-') ans = a - b;
    else if (op == '*') ans = a * b;
    else if (op == '/' && b != 0) ans = a / b;

    send(client_fd, (char*)&ans, sizeof(ans), 0);

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}
