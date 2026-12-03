# Questions 5, 6, 7: Sliding Window Protocols in C++ (Peer-to-Peer)

Simulates Sliding Window ARQ protocols over UDP Berkeley sockets (`<winsock2.h>`, `-lws2_32`) in peer-to-peer mode, with simulated packet loss so retransmissions are visible in both the console and Wireshark.

## Folders

- `one-bit-arq/` — **Question 5:** One-Bit (Stop-and-Wait) ARQ (`seq` `0`/`1`, simulated loss on `seq 1`)
- `go-back-n/` — **Question 6:** Go-Back-N ARQ (window `W = 3`, cumulative ACKs, simulated loss on `Frame_2`)
- `selective-repeat/` — **Question 7:** Selective Repeat ARQ (window `W = 3`, out-of-order buffering, selective ACKs, simulated loss on `Frame_1`)

## Compile & Run (Windows PowerShell with MinGW `g++`)

In any of the three folders (`one-bit-arq`, `go-back-n`, `selective-repeat`):
```powershell
g++ sender.cpp -o sender.exe -lws2_32
g++ receiver.cpp -o receiver.exe -lws2_32

# Terminal 1 (start receiver first): .\receiver.exe
# Terminal 2 (sender): .\sender.exe
```

> **Two-Machine Peer-to-Peer Mode:** Replace `"127.0.0.1"` in `inet_addr(...)` inside `sender.cpp` with the Receiver PC's IPv4 address (`ipconfig`), recompile, and run on both PCs.

## Wireshark Packet Trace Demonstration
1. Open **Wireshark** and select `Adapter for loopback traffic capture` (localhost) or `Wi-Fi` / `Ethernet` (two PCs).
2. Apply display filter: `udp.port == 8080`
3. Run `.\receiver.exe` and `.\sender.exe`.
4. Observe `FRAME` datagrams, missing `ACK` during simulated loss, retransmitted frames (1 frame for One-Bit / Selective Repeat, whole window for Go-Back-N), and `END`.
