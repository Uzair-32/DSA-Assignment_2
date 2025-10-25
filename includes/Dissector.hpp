#ifndef DISSECTOR_HPP
#define DISSECTOR_HPP

// ---------------------- HEADER FILES ----------------------
#include "Packet.hpp"       // Represents individual captured network packets
#include "PacketStack.hpp"  // Used to manage dissected protocol layers

#include <netinet/ip.h>     // For IPv4 header structures
#include <netinet/ip6.h>    // For IPv6 header structures
#include <netinet/tcp.h>    // For TCP header structures
#include <netinet/udp.h>    // For UDP header structures
#include <netinet/ether.h>  // For Ethernet header structures
#include <arpa/inet.h>      // For IP address conversions
#include <iostream>         // For console output

// ---------------------- NAMESPACE ----------------------
using namespace std;

// ---------------------- CLASS DEFINITION ----------------------
/*
 * The Dissector class is responsible for analyzing raw packet data
 * and breaking it down (dissecting) into its respective protocol layers.
 * 
 * For example:
 *   - Ethernet layer
 *   - IP / IPv6 layer
 *   - TCP / UDP layer
 *
 * The dissected information is then stored in a PacketStack object
 * for easy access and display by other components such as DisplayManager.
 */
class Dissector {
private:
    PacketStack stack;  // Stack used to store dissected packet layers

public:
    // Dissects the given packet and extracts protocol layer details
    void dissect(const Packet &pkt);
};

#endif // DISSECTOR_HPP
