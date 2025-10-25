#ifndef PACKET_HPP
#define PACKET_HPP

// ---------------------- HEADER FILES ----------------------
#include <string>     // For handling IP addresses and layer names
#include <vector>     // For storing raw bytes and layers
#include <ctime>      // For storing packet timestamps

// ---------------------- NAMESPACE ----------------------
using namespace std;

// ---------------------- CLASS DEFINITION ----------------------
/*
 * The Packet class represents a single network packet captured
 * from a network interface. It stores essential information such as:
 *  - Packet ID
 *  - Source and destination IP addresses
 *  - Raw binary data (payload)
 *  - Timestamp of capture
 *  - Protocol layers extracted by the Dissector
 *  - Packet size
 */
class Packet {
private:
    int id;                             // Unique identifier for each packet
    string srcIP;                       // Source IP address
    string dstIP;                       // Destination IP address
    vector<unsigned char> rawData;      // Raw binary packet data
    time_t timestamp;                   // Capture time
    vector<string> layers;              // List of dissected protocol layers
    size_t size;                        // Total packet size (in bytes)

public:
    // ---------------------- CONSTRUCTORS ----------------------

    // Default constructor
    Packet();

    // Constructor for manual packet creation (with known IPs and data)
    Packet(int id, const string& src, const string& dst,
           const vector<unsigned char>& data);

    // Constructor for raw packet data (e.g., from socket capture)
    Packet(int id, const unsigned char* buffer, size_t length);

    // ---------------------- GETTERS ----------------------

    const unsigned char* getData() const;        // Returns pointer to raw data
    int getID() const;                           // Returns packet ID
    string getSrcIP() const;                     // Returns source IP address
    string getDestIP() const;                    // Returns destination IP address
    time_t getTimestamp() const;                 // Returns capture timestamp
    const vector<unsigned char>& getRawData() const;  // Returns raw data buffer
    const vector<string>& getLayers() const;          // Returns dissected protocol layers
    size_t getSize() const;                           // Returns packet size

    // ---------------------- OTHER METHODS ----------------------

    void display() const;                        // Prints summary info about the packet
    void addLayer(const string& layer);          // Adds a protocol layer (used by Dissector)
    void setRawData(const vector<unsigned char>& data); // Sets or updates the raw packet data
};

#endif // PACKET_HPP
