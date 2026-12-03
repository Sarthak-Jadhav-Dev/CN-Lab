#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in receiver{};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(8080);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1"); // Change IP for another peer

    string filename;
    cout << "Enter filename to send (e.g. sample.py, sample.txt, sample.wav, sample.mp4): ";
    cin >> filename;

    ifstream file(filename, ios::binary);
    if (!file) {
        cout << "File not found\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    // 1. Send filename
    sendto(sock, filename.c_str(), filename.size(), 0, (struct sockaddr*)&receiver, sizeof(receiver));
    Sleep(10);

    // 2. Send file chunks
    char buffer[1024];
    while (!file.eof()) {
        file.read(buffer, sizeof(buffer));
        int bytes = file.gcount();
        if (bytes > 0) {
            sendto(sock, buffer, bytes, 0, (struct sockaddr*)&receiver, sizeof(receiver));
            Sleep(1);
        }
    }

    // 3. Send 0-byte packet to mark end of file
    sendto(sock, buffer, 0, 0, (struct sockaddr*)&receiver, sizeof(receiver));

    cout << "Sent '" << filename << "' successfully!\n";

    file.close();
    closesocket(sock);
    WSACleanup();
    return 0;
}
