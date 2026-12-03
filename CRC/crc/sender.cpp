#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

string mod2div(string data, string key) {
    int n = key.size();
    for (int i = 0; i <= (int)data.size() - n; i++) {
        if (data[i] == '1') {
            for (int j = 0; j < n; j++) {
                data[i + j] = (data[i + j] == key[j]) ? '0' : '1';
            }
        }
    }
    return data.substr(data.size() - (n - 1));
}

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

    string data, key;
    cout << "Enter binary data (e.g. 100100): ";
    cin >> data;
    cout << "Enter generator key (e.g. 1101): ";
    cin >> key;

    string padded = data + string(key.size() - 1, '0');
    string rem = mod2div(padded, key);
    string codeword = data + rem;

    cout << "CRC Remainder: " << rem << endl;
    cout << "Codeword:      " << codeword << endl;

    int flip;
    cout << "Flip a bit index to simulate error (0-" << codeword.size() - 1 << ", or -1 for none): ";
    cin >> flip;
    if (flip >= 0 && flip < (int)codeword.size()) {
        codeword[flip] = (codeword[flip] == '0') ? '1' : '0';
        cout << "Transmitted (with error): " << codeword << endl;
    }

    string msg = codeword + " " + key;
    send(sock, msg.c_str(), msg.size(), 0);

    closesocket(sock);
    WSACleanup();
    return 0;
}
