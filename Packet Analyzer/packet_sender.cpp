// PACKET SENDER - Simple TCP & UDP client for Wireshark analysis
// Compile: g++ packet_sender.cpp -o packet_sender -lws2_32

#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

const int PORT = 5000;
string receiverIP;

// Helper: builds an IPv4 address struct (IP + Port)
sockaddr_in makeAddr(const string& ip, int port)
{
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);                 // host to network byte order
    addr.sin_addr.s_addr = inet_addr(ip.c_str());
    return addr;
}

// ---------------- TCP MODE ----------------
void tcpMode()
{
    // 1. Create TCP socket (SOCK_STREAM)
    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == INVALID_SOCKET) { cout << "Socket failed!\n"; return; }

    // 2. Connect to receiver (Wireshark: SYN, SYN-ACK, ACK)
    sockaddr_in server = makeAddr(receiverIP, PORT);
    if (connect(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed! Start receiver in TCP mode first.\n";
        closesocket(s);
        return;
    }

    cout << "Connected! Type a message, /big (4000 bytes), or /quit:\n";
    string msg;
    char buf[5000];

    while (true)
    {
        cout << "TCP> ";
        getline(cin, msg);
        if (msg == "/quit") break;
        if (msg.empty()) continue;
        if (msg == "/big") msg = string(4000, 'A'); // triggers TCP segmentation

        // 3. Send message & wait for echo
        send(s, msg.c_str(), msg.size(), 0);

        int n = recv(s, buf, sizeof(buf), 0);
        if (n <= 0) { cout << "Receiver disconnected.\n"; break; }

        if (n <= 100) cout << "Echo: " << string(buf, n) << "\n";
        else          cout << "Echo: " << n << " bytes\n";
    }

    // 4. Close connection (Wireshark: FIN, ACK)
    closesocket(s);
}

// ---------------- UDP MODE ----------------
void udpMode()
{
    // 1. Create UDP socket (SOCK_DGRAM)
    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s == INVALID_SOCKET) { cout << "Socket failed!\n"; return; }

    // Optional: 3-second receive timeout so UDP doesn't hang if no reply
    DWORD timeout = 3000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));

    sockaddr_in server = makeAddr(receiverIP, PORT);
    cout << "UDP ready! Type a message, /big (4000 bytes), or /quit:\n";

    string msg;
    char buf[5000];

    while (true)
    {
        cout << "UDP> ";
        getline(cin, msg);
        if (msg == "/quit")
        {
            sendto(s, "/quit", 5, 0, (sockaddr*)&server, sizeof(server));
            break;
        }
        if (msg.empty()) continue;
        if (msg == "/big") msg = string(4000, 'A'); // triggers IP fragmentation

        // 2. Send datagram (no connect/handshake needed)
        sendto(s, msg.c_str(), msg.size(), 0, (sockaddr*)&server, sizeof(server));

        // 3. Wait for echo
        int n = recvfrom(s, buf, sizeof(buf), 0, NULL, NULL);
        if (n <= 0) { cout << "No reply (timeout or receiver not running).\n"; continue; }

        if (n <= 100) cout << "Echo: " << string(buf, n) << "\n";
        else          cout << "Echo: " << n << " bytes\n";
    }

    // 4. Close socket
    closesocket(s);
}

// ---------------- MAIN MENU ----------------
int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa); // Initialize Winsock

    cout << "Enter receiver IP (e.g. 127.0.0.1): ";
    getline(cin, receiverIP);

    while (true)
    {
        cout << "\n--- PACKET SENDER (" << receiverIP << ":" << PORT << ") ---\n"
             << "1. TCP  2. UDP  3. Change IP  4. Exit\nChoice: ";

        int choice;
        if (!(cin >> choice)) break;
        cin.ignore(); // clear newline before next getline()

        if (choice == 1)      tcpMode();
        else if (choice == 2) udpMode();
        else if (choice == 3) { cout << "New IP: "; getline(cin, receiverIP); }
        else if (choice == 4) break;
        else                  cout << "Invalid choice!\n";
    }

    WSACleanup(); // Clean up Winsock
    return 0;
}
