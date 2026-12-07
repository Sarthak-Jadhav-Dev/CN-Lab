#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

//DWORD Is Generic Datatype
//WINAPI Is convetional keywords ehn we have to use Windows API

DWORD WINAPI receiveMessages(LPVOID param) {
    //LPVOID==-A generic pointer that receives an argument when the thread is created.
    SOCKET sock = *(SOCKET*)param;
    //SOCKET: Data type representing a socket.
    //(SOCKET*)param: Converts the generic pointer into a pointer to a socket.
    //*(SOCKET*)param: Dereferences the pointer and retrieves the actual socket value.
    char buffer[1024];
    while (true) {
        int bytes = recvfrom(sock, buffer, sizeof(buffer) - 1, 0, NULL, NULL);
        if (bytes > 0) {
            buffer[bytes] = '\0';
            cout << "\nPeer: " << buffer << "\nYou: ";
            cout.flush();//Forces the output buffer to be written to the console immediately
        }
    }
    return 0;
}
//Why we are using Function ? - As we want to make it work continously, even whwn we are sending or receiving
int main() {
    WSADATA wsa;//It stores information about the Windows Socket implementation.
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in myAddr{}, peerAddr{};
    myAddr.sin_family = AF_INET;
    myAddr.sin_port = htons(8081);
    myAddr.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (struct sockaddr*)&myAddr, sizeof(myAddr));

    peerAddr.sin_family = AF_INET;
    peerAddr.sin_port = htons(8080);
    peerAddr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Change IP for another peer

    cout << "UDP Peer 2 ready (listening on 8081, sending to 8080). Type 'exit' to quit.\n";

    CreateThread(NULL, 0, receiveMessages, &sock, 0, NULL);

    string msg;
    while (true) {
        cout << "You: ";
        getline(cin, msg);
        if (msg == "exit") break;
        sendto(sock, msg.c_str(), msg.size(), 0, (struct sockaddr*)&peerAddr, sizeof(peerAddr));
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
