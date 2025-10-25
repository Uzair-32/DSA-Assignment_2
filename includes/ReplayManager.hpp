#pragma once
#include "PacketQueue.hpp"
#include <iostream>
#include <thread>
#include <chrono>

class ReplayManager {
public:
    bool sendPacket(const Packet& pkt); // Simulated send
    void replayPackets(PacketQueue& queue);
};
