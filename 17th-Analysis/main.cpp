#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

int main() {
    ifstream file("sample.pcap", ios::binary);
    if (!file) {
        cout << "Cannot open sample.pcap\n";
        return 1;
    }

    file.seekg(24, ios::beg); // Skip 24-byte PCAP global header

    unsigned int hdr[4];      // hdr[2] = packet length
    unsigned char pkt[2048];
    int count = 0;

    while (file.read((char*)hdr, 16)) {
        int len = hdr[2];
        file.read((char*)pkt, len);
        if (!file) break;

        cout << "\n--- Packet " << ++count << " (" << len << " bytes) ---\n";

        // 1. Ethernet (bytes 0..13)
        int etherType = (pkt[12] << 8) | pkt[13];
        printf("Ethernet: %02x:%02x:%02x:%02x:%02x:%02x -> %02x:%02x:%02x:%02x:%02x:%02x | Type: 0x%04x\n",
               pkt[6], pkt[7], pkt[8], pkt[9], pkt[10], pkt[11],
               pkt[0], pkt[1], pkt[2], pkt[3], pkt[4], pkt[5], etherType);

        if (etherType != 0x0800) continue; // Only decode IPv4

        // 2. IPv4 (bytes 14..33)
        int proto = pkt[23];
        printf("IPv4:     %d.%d.%d.%d -> %d.%d.%d.%d | TTL: %d | Proto: %d\n",
               pkt[26], pkt[27], pkt[28], pkt[29],
               pkt[30], pkt[31], pkt[32], pkt[33], pkt[22], proto);

        // 3. TCP (6) / UDP (17) (starts at byte 34)
        int srcPort = (pkt[34] << 8) | pkt[35];
        int dstPort = (pkt[36] << 8) | pkt[37];

        if (proto == 6) {
            cout << "TCP:      Port " << srcPort << " -> " << dstPort << endl;
        } else if (proto == 17) {
            int udpLen = (pkt[38] << 8) | pkt[39];
            cout << "UDP:      Port " << srcPort << " -> " << dstPort << " | Len: " << udpLen << endl;
        }
    }

    file.close();
    return 0;
}
