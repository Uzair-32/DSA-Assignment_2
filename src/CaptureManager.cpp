#include "../includes/CaptureManager.hpp"
#include <thread>
#include <chrono>
#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/if_ether.h>

using namespace std;

// Constructor: initializes CaptureManager with queue reference and interface name
CaptureManager::CaptureManager(PacketQueue &q, const string &iface)
    : queue(q), interfaceName(iface), capturing(false) {}

// Destructor: closes the raw socket if open
CaptureManager::~CaptureManager() {
    if (rawSocket > 0)
        close(rawSocket);
}

// Starts packet capture on the given interface
bool CaptureManager::startCapture() {
    rawSocket = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (rawSocket < 0) {
        perror("Socket creation failed (need root privileges)");
        return false;
    }

    capturing = true;
    // Launch capture loop in a detached thread
    thread(&CaptureManager::captureLoop, this).detach();
    return true;
}

// Stops packet capture
void CaptureManager::stopCapture() {
    capturing = false;
    close(rawSocket);
}

// Main capture loop: reads raw packets and enqueues them
void CaptureManager::captureLoop() {
    unsigned char buffer[65536]; // large enough to hold full packet
    int id = 1;

    cout << "Starting continuous capture on interface: " << interfaceName << endl;

    while (capturing) {
        ssize_t dataSize = recvfrom(rawSocket, buffer, sizeof(buffer), 0, nullptr, nullptr);
        if (dataSize < 0) {
            perror("Packet read failed");
            continue;
        }

        Packet pkt(id++, buffer, dataSize);  // Create Packet object from raw data
        queue.enqueue(pkt);                  // Add packet to queue

        cout << "[Captured] Packet ID: " << pkt.getID()
             << " | Size: " << dataSize << " bytes" << endl;

        this_thread::sleep_for(chrono::milliseconds(50)); // small delay
    }

    cout << "Capture stopped." << endl;
}
