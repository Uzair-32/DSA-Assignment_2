#include "../includes/DisplayManager.hpp"
#include <iostream>

using namespace std;

// Display a summarized list of packets in the queue
void DisplayManager::showPacketList(const PacketQueue& queue) {
    cout << "\n--- Current Packet List ---\n";
    for (const auto& pkt : queue.getAll()) {
        cout << "ID: " << pkt.getID()
             << " | Timestamp: " << pkt.getTimestamp()
             << " | Src: " << pkt.getSrcIP()
             << " | Dst: " << pkt.getDestIP()
             << " | Size: " << pkt.getSize() << " bytes\n";
    }
}

// Display all dissected protocol layers for a single packet
void DisplayManager::showDissectedLayers(const Packet& pkt) {
    cout << "\n--- Dissected Layers for Packet ID: " << pkt.getID() << " ---\n";
    for (const auto& layer : pkt.getLayers())
        cout << "Layer: " << layer << endl;
}

// Display filtered packets with simulated delay
void DisplayManager::showFilteredPacketsWithDelay(const PacketQueue& queue) {
    cout << "\n--- Filtered Packets with Delay ---\n";
    for (const auto& pkt : queue.getAll()) {
        cout << "ID: " << pkt.getID()
             << " | Delay: " << pkt.getSize() / 1000.0 << " ms"
             << " | Src: " << pkt.getSrcIP()
             << " | Dst: " << pkt.getDestIP()
             << " | Size: " << pkt.getSize() << "\n";
    }
}
