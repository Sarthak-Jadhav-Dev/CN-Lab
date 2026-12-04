#include <iostream>
#include <sstream>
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
    return data.substr(data.size() - (n - 1));//remove the n-1 bits from remainder and return the remainder
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server_fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 5);
    cout << "CRC Receiver waiting on port 8080...\n";

    int len = sizeof(addr);
    SOCKET client_fd = accept(server_fd, (struct sockaddr*)&addr, &len);

    char buffer[256] = {0};
    recv(client_fd, buffer, sizeof(buffer) - 1, 0);

    string codeword, key;
    stringstream ss(buffer);
    ss >> codeword >> key;

    cout << "Received Codeword: " << codeword << " (Key: " << key << ")\n";

    string rem = mod2div(codeword, key);
    if (rem.find('1') == string::npos) {
        cout << "No error detected! Data: " << codeword.substr(0, codeword.size() - key.size() + 1) << endl;
    } else {
        cout << "Error detected! Remainder: " << rem << endl;
        // Single-bit error correction by testing each bit flip
        for (int i = 0; i < (int)codeword.size(); i++) {
            string test = codeword;
            test[i] = (test[i] == '0') ? '1' : '0';
            if (mod2div(test, key).find('1') == string::npos) {
                cout << "Corrected bit at index " << i << " -> Codeword: " << test << endl;
                cout << "Corrected Data: " << test.substr(0, test.size() - key.size() + 1) << endl;
                break;
            }
        }
    }

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}
