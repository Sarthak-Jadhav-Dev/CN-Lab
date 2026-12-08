// PACKET RECEIVER - Simple TCP & UDP server for Wireshark analysis
// Compile: g++ packet_receiver.cpp -o packet_receiver -lws2_32

#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

const int PORT = 5000;

// Helper: builds an IPv4 address listening on all interfaces (INADDR_ANY)
sockaddr_in makeListenAddr(int port)
{
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);       // host to network byte order
    addr.sin_addr.s_addr = INADDR_ANY; // accept from any network card / IP
    return addr;
}

// ---------------- TCP MODE ----------------
void tcpMode()
{
    // 1. Create TCP socket
    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);
    if (server == INVALID_SOCKET) { cout << "Socket failed!\n"; return; }

    // 2. Bind to port & start listening
    sockaddr_in addr = makeListenAddr(PORT);
    if (bind(server, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR ||
        listen(server, 1) == SOCKET_ERROR)
    {
        cout << "Bind/Listen failed! Is port " << PORT << " busy?\n";
        closesocket(server);
        return;
    }

    cout << "TCP waiting on port " << PORT << "...\n";

    // 3. Accept one client connection
    sockaddr_in client = {};
    int clientLen = sizeof(client);
    SOCKET c = accept(server, (sockaddr*)&client, &clientLen);
    closesocket(server); // stop listening after accepting 1 sender

    if (c == INVALID_SOCKET) { cout << "Accept failed!\n"; return; }
    cout << "Connected: " << inet_ntoa(client.sin_addr) << "\n";

    // 4. Receive & echo back until sender disconnects
    char buf[5000];
    int n;
    while ((n = recv(c, buf, sizeof(buf), 0)) > 0)
    {
        if (n <= 100) cout << "Received (" << n << "B): " << string(buf, n) << "\n";
        else          cout << "Received (" << n << "B): [long message]\n";

        send(c, buf, n, 0); // echo back
    }

    // 5. Close client socket
    closesocket(c);
    cout << "Sender disconnected.\n";
}

// ---------------- UDP MODE ----------------
void udpMode()
{
    // 1. Create UDP socket
    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s == INVALID_SOCKET) { cout << "Socket failed!\n"; return; }

    // 2. Bind to port (no listen/accept in UDP)
    sockaddr_in addr = makeListenAddr(PORT);
    if (bind(s, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        cout << "Bind failed! Is port " << PORT << " busy?\n";
        closesocket(s);
        return;
    }

    cout << "UDP waiting on port " << PORT << "...\n";

    // 3. Receive datagrams & echo back to sender's address
    char buf[5000];
    while (true)
    {
        sockaddr_in from = {};
        int fromLen = sizeof(from);

        int n = recvfrom(s, buf, sizeof(buf), 0, (sockaddr*)&from, &fromLen);
        if (n <= 0) continue;

        string msg(buf, n);
        if (msg == "/quit") { cout << "Sender finished.\n"; break; }

        if (n <= 100) cout << "From " << inet_ntoa(from.sin_addr) << " (" << n << "B): " << msg << "\n";
        else          cout << "From " << inet_ntoa(from.sin_addr) << " (" << n << "B): [long message]\n";

        sendto(s, buf, n, 0, (sockaddr*)&from, fromLen); // echo back
    }

    // 4. Close socket
    closesocket(s);
}

// ---------------- MAIN MENU ----------------
int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa); // Initialize Winsock

    while (true)
    {
        cout << "\n--- PACKET RECEIVER (Port " << PORT << ") ---\n"
             << "1. TCP  2. UDP  3. Exit\nChoice: ";

        int choice;
        if (!(cin >> choice)) break;

        if (choice == 1)      tcpMode();
        else if (choice == 2) udpMode();
        else if (choice == 3) break;
        else                  cout << "Invalid choice!\n";
    }

    WSACleanup(); // Clean up Winsock
    return 0;
}
