#include <iostream>
#include <sstream>
#include <cmath>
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

    cout << "Trigonometry Server waiting...\n";

    int len = sizeof(address);
    client_fd = accept(server_fd, (struct sockaddr*)&address, &len);

    recv(client_fd, buffer, sizeof(buffer), 0);
    cout << "Received: " << buffer << endl;

    string func;
    double deg, ans = 0;
    stringstream ss(buffer);
    ss >> func >> deg;

    double rad = deg * 3.14159265358979323846 / 180.0;
    string reply;

    if (func == "sin") ans = sin(rad);
    else if (func == "cos") ans = cos(rad);
    else if (func == "tan") ans = tan(rad);
    else reply = "Error: Use sin, cos, or tan";

    if (reply.empty()) reply = to_string(ans);
    send(client_fd, reply.c_str(), reply.size(), 0);

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}
