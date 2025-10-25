#include "../includes/Dissector.hpp"
#include <iostream>
#include <netinet/if_ether.h>
#include <netinet/ip.h>
#include <netinet/ip6.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <arpa/inet.h>

using namespace std;

// Dissects the given packet into its protocol layers
void Dissector::dissect(const Packet &pkt) {
    stack.push("Ethernet");

    const unsigned char *buffer = pkt.getData();
    struct ethhdr *eth = (struct ethhdr *)buffer;

    if (ntohs(eth->h_proto) == ETH_P_IP) {
        stack.push("IPv4");

        struct iphdr *ip = (struct iphdr *)(buffer + sizeof(struct ethhdr));
        if (ip->protocol == IPPROTO_TCP) {
            stack.push("TCP");
        } else if (ip->protocol == IPPROTO_UDP) {
            stack.push("UDP");
        }

    } else if (ntohs(eth->h_proto) == ETH_P_IPV6) {
        stack.push("IPv6");

        struct ip6_hdr *ip6 = (struct ip6_hdr *)(buffer + sizeof(struct ethhdr));
        if (ip6->ip6_nxt == IPPROTO_TCP) {
            stack.push("TCP");
        } else if (ip6->ip6_nxt == IPPROTO_UDP) {
            stack.push("UDP");
        }
    }

    // Print the dissection result
    cout << "\n[Dissection] Packet ID: " << pkt.getID() << endl;
    while (!stack.isEmpty()) {
        cout << "Layer: " << stack.pop() << endl;
    }
}
