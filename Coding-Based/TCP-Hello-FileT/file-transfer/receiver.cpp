#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock;
    struct sockaddr_in server{};
    char buffer[1024];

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

    ofstream file("received.txt", ios::binary);
    int bytes;
    while ((bytes = recv(sock, buffer, sizeof(buffer), 0)) > 0) {
        //recv(sock, buffer, sizeof(buffer), 0) means rec that, and store them into bytes var, 
        //if bytes have something that is >0 then write them into file else stop the loop
        file.write(buffer, bytes);
    }

    cout << "File received successfully!\n";

    file.close();
    closesocket(sock);
    WSACleanup();
    return 0;
}
