#ifndef CAPTUREMANAGER_HPP
#define CAPTUREMANAGER_HPP

// ---------------------- HEADER FILES ----------------------
#include <iostream>          // For console output
#include <thread>            // For threading support
#include <atomic>            // For atomic variables (used for thread-safe flags)
#include <chrono>            // For timing operations
#include <cstring>           // For C-style string functions (like memset)
#include <netinet/in.h>      // For sockaddr_in structure
#include <arpa/inet.h>       // For inet_ntoa and related functions
#include <sys/socket.h>      // For socket operations
#include <netinet/ip.h>      // For IP header structure
#include <netinet/ether.h>   // For Ethernet header structure
#include <unistd.h>          // For close() function

#include "Packet.hpp"        // Custom class representing a network packet
#include "PacketQueue.hpp"   // Thread-safe queue for packet storage

// ---------------------- NAMESPACE ----------------------
using namespace std;

// ---------------------- CLASS DEFINITION ----------------------
/*
 * The CaptureManager class is responsible for capturing raw network packets
 * from a specific network interface and pushing them into a thread-safe queue.
 * It uses a raw socket to receive packets directly from the network interface.
 */
class CaptureManager {
private:
    int rawSocket;          // File descriptor for the raw socket
    string interfaceName;   // Name of the network interface to capture from
    PacketQueue &queue;     // Reference to the shared packet queue
    atomic<bool> capturing; // Flag indicating whether capturing is active

public:
    // Constructor: Initializes the CaptureManager with a queue and interface name
    CaptureManager(PacketQueue &q, const string &iface);

    // Destructor: Cleans up resources (e.g., closes socket)
    ~CaptureManager();

    // Starts packet capturing in a separate thread
    bool startCapture();

    // Stops packet capturing safely
    void stopCapture();

    // Main capture loop that runs while capturing is active
    void captureLoop();
};

#endif // CAPTUREMANAGER_HPP
