# Problem 18: TCP Multithreaded Chat in C++

Implements full-duplex peer-to-peer chat using TCP Berkeley socket primitives (`socket`, `bind`, `listen`, `accept`, `connect`, `send`, `recv`, `closesocket`) with Winsock2 and a background receiver thread (`CreateThread`).

## Files
- `server.cpp` (Peer 1 — listens on port `8080`)
- `client.cpp` (Peer 2 — connects to `127.0.0.1:8080`)

## Compile & Run (Windows PowerShell with MinGW `g++`)
```powershell
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32

# Terminal 1: .\server.exe
# Terminal 2: .\client.exe
```

> **Two-Machine Peer-to-Peer Mode:** Replace `"127.0.0.1"` in `client.cpp` with Peer 1's IPv4 address (`ipconfig`), recompile, and run on both PCs.

## Wireshark Capture
1. Select `Adapter for loopback traffic capture` (localhost) or `Wi-Fi` / `Ethernet` (two PCs).
2. Filter: `tcp.port == 8080`
3. Observe `SYN`/`SYN, ACK`/`ACK` handshake, bidirectional `PSH, ACK` chat messages (**Follow → TCP Stream**), and `FIN, ACK` teardown on `exit`.
