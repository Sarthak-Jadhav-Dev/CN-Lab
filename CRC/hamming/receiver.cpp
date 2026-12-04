#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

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
    cout << "Hamming Receiver waiting on port 8080...\n";

    int len = sizeof(addr);
    SOCKET client_fd = accept(server_fd, (struct sockaddr*)&addr, &len);

    char buffer[64] = {0};
    recv(client_fd, buffer, sizeof(buffer) - 1, 0);
    string codeword(buffer);//convert the aboe buffer c style string in cpp style string
    cout << "Received Hamming Code: " << codeword << endl;

    int h[12] = {0};
    for (int j = 1; j <= 11; j++){
        h[j] = codeword[j - 1] - '0';//integer convertion +'0 makes charachter conv
    }

    int errPos = 0;
    for (int p : {1, 2, 4, 8}) {
        int parity = 0;
        for (int j = 1; j <= 11; j++) {
            if (j & p){//it means j==p 
                parity ^= h[j];
            }
        }
        if (parity != 0) errPos += p;//for a valid even parity the result should be 0, so if it is not 0, then count it in error possition
    }

    if (errPos == 0) {
        cout << "No error detected!\n";
    } else {
        cout << "Error detected at bit position: " << errPos << endl;
        h[errPos] ^= 1;//sice error is detected fliping the bit by xor 1
        cout << "Corrected Code:        ";
        for (int j = 1; j <= 11; j++){
            cout << h[j];
        }
        cout << endl;
    }

    int dataPos[7] = {3, 5, 6, 7, 9, 10, 11};
    int ascii = 0;
    for (int i = 0; i < 7; i++) {
        ascii = (ascii << 1) | h[dataPos[i]];
    }
//     Shifts ascii left by 1 bit (<< 1) and appends (|) each data bit from MSB (h[3]) to LSB (h[11]):

// i = 0 (h[3] = 1): 0000001 (1)
// i = 1 (h[5] = 0): 0000010 (2)
// i = 2 (h[6] = 0): 0000100 (4)
// i = 3 (h[7] = 0): 0001000 (8)
// i = 4 (h[9] = 0): 0010000 (16)
// i = 5 (h[10] = 0): 0100000 (32)
// i = 6 (h[11] = 1): 1000001 (65)
    cout << "Decoded ASCII Character: " << (char)ascii << endl;

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}
