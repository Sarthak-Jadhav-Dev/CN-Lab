#include <iostream>
#include <sstream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server_fd, client_fd;
    struct sockaddr_in address{};
    char buffer[1024] = {0};

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 5);

    cout << "Arithmetic Server waiting...\n";

    int len = sizeof(address);
    client_fd = accept(server_fd, (struct sockaddr*)&address, &len);

    recv(client_fd, buffer, sizeof(buffer), 0);
    cout << "Received: " << buffer << endl;

    double a, b, ans = 0;
    char op;
    stringstream ss(buffer);
    ss >> a >> op >> b;

    string reply;
    if (op == '+') ans = a + b;
    else if (op == '-') ans = a - b;
    else if (op == '*') ans = a * b;
    else if (op == '/') {
        if (b == 0) reply = "Error: Division by zero";
        else ans = a / b;
    } else {
        reply = "Error: Invalid operator";
    }

    if (reply.empty()) reply = to_string(ans);
    send(client_fd, reply.c_str(), reply.size(), 0);//c_str makes the cpp style string to c style string , means its return a char &p to first element of string

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}
