#include "../includes/ReplayManager.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>

using namespace std;

// Simulates sending a packet; returns false on failure
bool ReplayManager::sendPacket(const Packet& pkt) {
    // Simulate random failure based on packet size
    if (pkt.getSize() > 1500) return false; // Oversized packet
    if (rand() % 10 < 2) return false;     // 20% chance of random failure

    this_thread::sleep_for(chrono::milliseconds(pkt.getSize() / 1000)); // Simulated delay
    return true;
}

// Replays packets from the queue with retry and backup logic
void ReplayManager::replayPackets(PacketQueue& queue) {
    PacketQueue backupQueue;

    cout << "\n[Replay] Starting packet replay..." << endl;

    while (!queue.isEmpty()) {
        Packet pkt = queue.dequeue();
        int retries = 0;
        bool sent = false;

        // Retry sending up to 2 times
        while (retries < 2 && !sent) {
            if (sendPacket(pkt)) {
                cout << "[Replay] Sent Packet ID: " << pkt.getID()
                     << " | Size: " << pkt.getSize()
                     << " | Delay: " << pkt.getSize() / 1000.0 << " ms" << endl;
                sent = true;
            } else {
                cerr << "[Replay Error] Failed to send Packet ID: " << pkt.getID()
                     << " (Attempt " << retries + 1 << ")" << endl;
                retries++;
            }
        }

        // Move to backup queue if still failed
        if (!sent) {
            backupQueue.enqueue(pkt);
            cerr << "[Backup] Packet ID: " << pkt.getID() << " moved to backup queue." << endl;
        }
    }

    // Retry backup packets
    if (!backupQueue.isEmpty()) {
        cout << "\n[Replay] Retrying backup packets...\n";
        while (!backupQueue.isEmpty()) {
            Packet pkt = backupQueue.dequeue();
            if (sendPacket(pkt))
                cout << "[Replay] Backup packet sent successfully (ID: " << pkt.getID() << ")\n";
            else
                cerr << "[Replay Error] Backup packet failed permanently (ID: " << pkt.getID() << ")\n";
        }
    }

    cout << "\n[Replay] All replay operations complete.\n";
}
