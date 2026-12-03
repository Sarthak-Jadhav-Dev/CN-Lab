# Problem 19: UDP Multithreaded Chat in C++

Implements full-duplex peer-to-peer chat using UDP Berkeley socket primitives (`socket`, `bind`, `sendto`, `recvfrom`, `closesocket`) with Winsock2 and a background receiver thread (`CreateThread`).

## Files
- `server.cpp` (Peer 1 — binds `8080`, sends to `8081`)
- `client.cpp` (Peer 2 — binds `8081`, sends to `8080`)

## Compile & Run (Windows PowerShell with MinGW `g++`)
```powershell
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32

# Terminal 1: .\server.exe
# Terminal 2: .\client.exe
```

> **Two-Machine Peer-to-Peer Mode:** Replace `"127.0.0.1"` in both `server.cpp` and `client.cpp` with the other peer's IPv4 address (`ipconfig`), recompile, and run on both PCs.

## Wireshark Capture
1. Select `Adapter for loopback traffic capture` (localhost) or `Wi-Fi` / `Ethernet` (two PCs).
2. Filter: `udp.port == 8080 or udp.port == 8081`
3. Observe connectionless UDP datagrams (no handshake or teardown) carrying each chat message (**Follow → UDP Stream**).
