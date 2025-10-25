#pragma once

// ---------------------- HEADER FILES ----------------------
#include "PacketQueue.hpp"   // For accessing stored packets
#include <iostream>          // For console output
#include <iomanip>           // For formatted display output

// ---------------------- NAMESPACE ----------------------
using namespace std;

// ---------------------- CLASS DEFINITION ----------------------
/*
 * The DisplayManager class handles all output and visualization
 * of packet data in the network monitor. It is responsible for:
 *  - Displaying a list of captured packets
 *  - Showing dissected packet layers (Ethernet, IP, etc.)
 *  - Displaying filtered packets with a slight delay to simulate live capture
 */
class DisplayManager {
public:
    // Displays a summarized list of packets currently in the queue
    void showPacketList(const PacketQueue& queue);

    // Displays detailed, dissected information about a single packet
    void showDissectedLayers(const Packet& pkt);

    // Displays filtered packets with a delay (e.g., for animation or simulation)
    void showFilteredPacketsWithDelay(const PacketQueue& queue);
};
