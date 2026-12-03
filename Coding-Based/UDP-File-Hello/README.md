# Question 13: UDP File Transfer (Script, Text, Audio, Video) in C++

Implements Question 13 using UDP Berkeley socket primitives (`socket`, `bind`, `sendto`, `recvfrom`, `closesocket`) via Windows Winsock2 (`<winsock2.h>`) in peer-to-peer mode.

## Files
- `sender.cpp` — Sends any file (`sample.py`, `sample.txt`, `sample.wav`, `sample.mp4`) in 1024-byte UDP datagrams followed by a 0-byte EOF datagram.
- `receiver.cpp` — Receives the filename and file chunks, saving `received_<filename>`.
- Sample files:
  - `sample.py` (Script)
  - `sample.txt` (Text)
  - `sample.wav` (Audio)
  - `sample.mp4` (Video)

## Compile & Run (Windows PowerShell with MinGW `g++`)
```powershell
g++ sender.cpp -o sender.exe -lws2_32
g++ receiver.cpp -o receiver.exe -lws2_32

# Terminal 1 (start receiver first): .\receiver.exe
# Terminal 2 (sender): .\sender.exe   -> enter sample.py / sample.txt / sample.wav / sample.mp4
```

> **Two-Machine Peer-to-Peer Mode (Wired / Wireless):**  
> Find the Receiver PC's IP (`ipconfig`), replace `"127.0.0.1"` in `inet_addr(...)` inside `sender.cpp` with that IP, recompile, and run `.\receiver.exe` on PC 1 and `.\sender.exe` on PC 2.

## Wireshark Packet Trace Demonstration
1. Open **Wireshark** and select `Adapter for loopback traffic capture` (localhost) or `Wi-Fi` / `Ethernet` (two PCs).
2. Apply display filter: `udp.port == 8080`
3. Run `.\receiver.exe` and `.\sender.exe` for each file type.
4. Observe connectionless UDP datagrams (no 3-way handshake or FIN teardown): first datagram carries the filename, subsequent datagrams carry 1024-byte payload chunks, and the final 0-byte UDP datagram signals EOF.
