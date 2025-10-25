#include "../includes/FilterManager.hpp"
#include <iostream>

using namespace std;

// Filters packets from inputQueue based on source/destination IP and size threshold
void FilterManager::filterPackets(PacketQueue &inputQueue, PacketQueue &filteredQueue,
                                  const string &srcIP, const string &destIP, int threshold) {
    while (!inputQueue.isEmpty()) {
        Packet pkt = inputQueue.dequeue();

        // Check if packet matches source and destination IP
        if (pkt.getSrcIP() == srcIP && pkt.getDestIP() == destIP) {
            // Check size against threshold
            if (pkt.getSize() <= threshold) {
                filteredQueue.enqueue(pkt);
                cout << "[Filter] Packet ID: " << pkt.getID() << " passed filter\n";
            } else {
                cout << "[Filter] Packet ID: " << pkt.getID() << " skipped (oversized)\n";
            }
        }
    }
}
