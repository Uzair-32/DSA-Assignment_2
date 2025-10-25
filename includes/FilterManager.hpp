#ifndef FILTERMANAGER_HPP
#define FILTERMANAGER_HPP

// ---------------------- HEADER FILES ----------------------
#include "Packet.hpp"        // For packet representation
#include "PacketQueue.hpp"   // For managing queues of packets
#include <iostream>          // For input/output operations

// ---------------------- NAMESPACE ----------------------
using namespace std;

// ---------------------- CLASS DEFINITION ----------------------
/*
 * The FilterManager class is responsible for applying filtering logic
 * to captured network packets. It takes packets from an input queue,
 * checks them against filtering conditions (like source/destination IPs,
 * or packet size thresholds), and stores the filtered results in another queue.
 *
 * This helps in isolating packets of interest — for example, only packets
 * between specific hosts or packets exceeding a given size limit.
 */
class FilterManager {
public:
    /*
     * Filters packets based on the provided parameters:
     * 
     * @param inputQueue   Reference to the queue containing all captured packets
     * @param filteredQueue Reference to the queue that will store matching packets
     * @param srcIP        Source IP address to match (optional)
     * @param destIP       Destination IP address to match (optional)
     * @param threshold    Minimum packet size in bytes (default = 1500)
     *
     * The function moves all packets matching the filter conditions
     * from the input queue to the filtered queue.
     */
    void filterPackets(PacketQueue &inputQueue, PacketQueue &filteredQueue,
                       const string &srcIP, const string &destIP, int threshold = 1500);
};

#endif // FILTERMANAGER_HPP
