# Question 12: TCP Berkeley Sockets (Audio & Video File Transfer) in C++

Implements Question 12 using TCP Berkeley socket primitives (`socket`, `bind`, `listen`, `accept`, `connect`, `send`, `recv`, `closesocket`) via Windows Winsock2 (`<winsock2.h>`) in peer-to-peer mode.

## Folders

- `audio/` — **Part (a): Audio File Transfer**
  - `sender.cpp` (Peer 1 / Server — sends `sample.wav`)
  - `receiver.cpp` (Peer 2 / Client — saves `received.wav`)
  - `sample.wav` (Sample test audio file)
- `video/` — **Part (b): Video File Transfer**
  - `sender.cpp` (Peer 1 / Server — sends `sample.mp4`)
  - `receiver.cpp` (Peer 2 / Client — saves `received.mp4`)
  - `sample.mp4` (Sample test video file)

## Compile & Run (Windows PowerShell with MinGW `g++`)

### Part (a): Audio File Transfer
```powershell
cd audio
g++ sender.cpp -o sender.exe -lws2_32
g++ receiver.cpp -o receiver.exe -lws2_32

# Terminal 1: .\sender.exe
# Terminal 2: .\receiver.exe
```

### Part (b): Video File Transfer
```powershell
cd video
g++ sender.cpp -o sender.exe -lws2_32
g++ receiver.cpp -o receiver.exe -lws2_32

# Terminal 1: .\sender.exe
# Terminal 2: .\receiver.exe
```

> **Two-Machine Peer-to-Peer Mode (Wired / Wireless):**  
> Find Peer 1's IP (`ipconfig`), replace `"127.0.0.1"` in `inet_addr(...)` inside `receiver.cpp` with Peer 1's IP, recompile, and run on both machines.

## Wireshark Packet Trace Demonstration

1. Open **Wireshark** and select the interface (`Adapter for loopback traffic capture` for `127.0.0.1`, or `Wi-Fi` / `Ethernet` for two-machine P2P).
2. Apply display filter: `tcp.port == 8080`
3. Run `.\sender.exe` and `.\receiver.exe`.
4. Observe the 3-way handshake (`SYN`, `SYN, ACK`, `ACK`), `PSH, ACK` binary media chunks, and `FIN, ACK` teardown.
