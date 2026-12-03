# Question 11: TCP Berkeley Sockets (Arithmetic & Trigonometry Calculators) in C++

Implements Question 11 using TCP Berkeley socket primitives (`socket`, `bind`, `listen`, `accept`, `connect`, `send`, `recv`, `closesocket`) via Windows Winsock2 (`<winsock2.h>`) in peer-to-peer mode.

## Folders

- `arithmetic/` — **Part (a): Calculator (Arithmetic)** (`+`, `-`, `*`, `/`)
  - `server.cpp` (Peer 1 / Server)
  - `client.cpp` (Peer 2 / Client)
- `trigonometry/` — **Part (b): Calculator (Trigonometry)** (`sin`, `cos`, `tan` in degrees)
  - `server.cpp` (Peer 1 / Server)
  - `client.cpp` (Peer 2 / Client)

## Compile & Run (Windows PowerShell with MinGW `g++`)

### Part (a): Arithmetic Calculator
```powershell
cd arithmetic
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32

# Terminal 1: .\server.exe
# Terminal 2: .\client.exe   (e.g. enter: 10 + 5)
```

### Part (b): Trigonometry Calculator
```powershell
cd trigonometry
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32

# Terminal 1: .\server.exe
# Terminal 2: .\client.exe   (e.g. enter: sin 30)
```

> **Two-Machine Peer-to-Peer Mode (Wired / Wireless):**  
> Find Peer 1's IP (`ipconfig`), replace `"127.0.0.1"` in `inet_addr(...)` inside `client.cpp` with Peer 1's IP, recompile, and run on both machines.

## Wireshark Packet Trace Demonstration

1. Open **Wireshark** and select the interface (`Adapter for loopback traffic capture` for `127.0.0.1`, or `Wi-Fi` / `Ethernet` for two-machine P2P).
2. Apply display filter: `tcp.port == 8080`
3. Run `.\server.exe` and `.\client.exe`.
4. Observe the 3-way handshake (`SYN`, `SYN, ACK`, `ACK`), `PSH, ACK` request/result packets (use **Right-click → Follow → TCP Stream**), and `FIN, ACK` teardown.
