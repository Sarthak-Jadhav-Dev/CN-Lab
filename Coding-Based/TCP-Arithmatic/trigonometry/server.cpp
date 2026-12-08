#include <iostream>
#include <cmath>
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

    cout << "Trigonometry Server waiting...\n";

    int len = sizeof(address);
    client_fd = accept(server_fd, (struct sockaddr*)&address, &len);

    char func[16] = {0};
    double deg = 0, ans = 0;

    recv(client_fd, func, sizeof(func), 0);
    recv(client_fd, (char*)&deg, sizeof(deg), 0);
    cout << "Received: " << func << " " << deg << endl;

    double rad = deg * 3.14159265 / 180.0;
    string f(func);
    if (f == "sin") ans = sin(rad);
    else if (f == "cos") ans = cos(rad);
    else if (f == "tan") ans = tan(rad);

    send(client_fd, (char*)&ans, sizeof(ans), 0);

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}
