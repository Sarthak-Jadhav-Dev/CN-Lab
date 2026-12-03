# Questions 3 & 4: Hamming Code & CRC Error Detection/Correction in C++ (Peer-to-Peer)

Implements Hamming(11,7) for 7-bit ASCII and CRC error detection/correction over TCP Berkeley sockets (`<winsock2.h>`, `-lws2_32`) in peer-to-peer mode.

## Folders

- `hamming/` — **Question 3:** 7-bit ASCII Hamming(11,7) encoding, optional single-bit error injection, syndrome detection, correction, and ASCII decoding.
- `crc/` — **Question 4:** Modulo-2 CRC encoding, optional single-bit error injection, remainder check, and single-bit error correction.

## Compile & Run (Windows PowerShell with MinGW `g++`)

In either `hamming/` or `crc/`:
```powershell
g++ -std=c++11 sender.cpp -o sender.exe -lws2_32
g++ -std=c++11 receiver.cpp -o receiver.exe -lws2_32

# Terminal 1 (start receiver first): .\receiver.exe
# Terminal 2 (sender): .\sender.exe
```

> **Two-Machine Peer-to-Peer Mode:** Replace `"127.0.0.1"` in `inet_addr(...)` inside `sender.cpp` with the Receiver PC's IPv4 address (`ipconfig`), recompile, and run on both PCs.

## Wireshark Packet Trace Demonstration
1. Open **Wireshark** and select `Adapter for loopback traffic capture` (localhost) or `Wi-Fi` / `Ethernet` (two PCs).
2. Apply display filter: `tcp.port == 8080`
3. Run `.\receiver.exe` and `.\sender.exe`.
4. Observe the TCP 3-way handshake, the `PSH, ACK` packet carrying the transmitted codeword (**Right-click → Follow → TCP Stream**), and `FIN, ACK` teardown.
