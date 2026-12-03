# Question 10: TCP Berkeley Sockets (Hello & File Transfer) in C++

Implements Question 10 using TCP Berkeley socket primitives (`socket`, `bind`, `listen`, `accept`, `connect`, `send`, `recv`, `closesocket`) via Windows Winsock2 (`<winsock2.h>`) in peer-to-peer mode.

## Folders

- `hello/` — **Part (a): Say Hello to Each Other**
  - `sender.cpp` (Peer 1 / Server)
  - `reciever.cpp` (Peer 2 / Client)
- `file-transfer/` — **Part (b): File Transfer**
  - `sender.cpp` (Peer 1 / Server — sends `sample.txt`)
  - `receiver.cpp` (Peer 2 / Client — saves `received.txt`)
  - `sample.txt` (Sample input file)

## Compile & Run (Windows PowerShell with MinGW `g++`)

> Always link `-lws2_32` for Winsock2.

### Part (a): Say Hello
```powershell
cd hello
g++ sender.cpp -o sender.exe -lws2_32
g++ reciever.cpp -o reciever.exe -lws2_32

# Terminal 1: .\sender.exe
# Terminal 2: .\reciever.exe
```

### Part (b): File Transfer
```powershell
cd file-transfer
g++ sender.cpp -o sender.exe -lws2_32
g++ receiver.cpp -o receiver.exe -lws2_32

# Terminal 1: .\sender.exe
# Terminal 2: .\receiver.exe
```

> **Two-Machine Peer-to-Peer Mode (Wired / Wireless):**  
> Find Peer 1's IP (`ipconfig`), replace `"127.0.0.1"` in `inet_addr(...)` inside `reciever.cpp` / `receiver.cpp` with Peer 1's IP, recompile, and run on both machines.

## Wireshark Packet Trace Demonstration

1. Open **Wireshark** and select the interface (`Adapter for loopback traffic capture` for `127.0.0.1`, or `Wi-Fi` / `Ethernet` for two-machine P2P).
2. Apply display filter: `tcp.port == 8080`
3. Run `.\sender.exe` and `.\receiver.exe` (or `.\reciever.exe`).
4. Observe:
   - **3-Way Handshake:** `SYN` → `SYN, ACK` → `ACK`
   - **Data Transfer (`PSH, ACK`):** Hello messages or `sample.txt` chunks (use **Right-click → Follow → TCP Stream** to view payload)
   - **Teardown:** `FIN, ACK` → `ACK` when `closesocket()` is called.
