#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server_fd, client_fd;
    struct sockaddr_in address{};//add address called map with data stype of sockaddr_in 
    char buffer[1024] = {0};

    server_fd = socket(AF_INET, SOCK_STREAM, 0);//0 means default protocols for 1st and 2nd param


    address.sin_family = AF_INET;//address family
    address.sin_port = htons(8080);//host to network short
    address.sin_addr.s_addr = INADDR_ANY;//take any in address

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 5);//5 = max no. of clients can be connected at a time(queue length)

    cout << "Server waiting for client...\n";

    int len = sizeof(address);
    client_fd = accept(server_fd, (struct sockaddr*)&address, &len);

    recv(client_fd, buffer, sizeof(buffer), 0);
    cout << "Client says: " << buffer << endl;

    string msg = "Hello Client!";
    send(client_fd, msg.c_str(), msg.size(), 0);

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}
