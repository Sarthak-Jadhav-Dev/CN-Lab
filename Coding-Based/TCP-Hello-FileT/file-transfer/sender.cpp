#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server_fd, client_fd;
    struct sockaddr_in address{};
    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 5);

    cout << "Sender waiting for receiver...\n";

    int len = sizeof(address);
    client_fd = accept(server_fd, (struct sockaddr*)&address, &len);

    ifstream file("sample.txt", ios::binary);
    if (!file) {
        cout << "File not found\n";
        closesocket(client_fd);
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    while (!file.eof()) {
        file.read(buffer, sizeof(buffer));//reads from the file and stores in buffer
        int bytes = file.gcount();//counts the number of bytes read
        if (bytes > 0) {
            send(client_fd, buffer, bytes, 0);
        }
    }

    cout << "File sent successfully!\n";

    file.close();
    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}
