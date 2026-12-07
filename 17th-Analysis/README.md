# Problem 17: Wireshark Packet Format Analyzer (Ethernet, IP, TCP, UDP) in C++

Analyzes `.pcap` packet capture files directly in C++ (no external `libpcap` library required) and prints **Ethernet**, **IPv4**, **TCP**, and **UDP** header fields plus a packet summary.

## Files
- `main.cpp` — Reads a `.pcap` file (`24`-byte global header + `16`-byte per-packet headers) and decodes Ethernet, IPv4, TCP, and UDP headers.
- `sample.pcap` — Sample capture file containing Ethernet + IPv4 + TCP and Ethernet + IPv4 + UDP packets.

## Compile & Run (Windows PowerShell / Linux)
```powershell
g++ main.cpp -o main.exe
.\main.exe
```

## Using Your Own Wireshark Capture
1. Capture traffic on your **Ethernet** interface in **Wireshark**.
2. Go to **File → Save As...**, choose **Wireshark/tcpdump/... - pcap (`*.pcap`)** (not `.pcapng`), and save it as `sample.pcap` in this folder.
3. Run `.\main.exe`.
