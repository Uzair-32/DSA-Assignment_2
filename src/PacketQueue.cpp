#include "../includes/PacketQueue.hpp"
#include <iostream>
#include <vector>

using namespace std;

// ---------------------- CONSTRUCTOR ----------------------
PacketQueue::PacketQueue() {
    front = 0;
    rear = -1;
    count = 0;
}

// ---------------------- QUEUE STATE ----------------------
bool PacketQueue::isEmpty() const {
    return count == 0;
}

bool PacketQueue::isFull() const {
    return count == MAX_QUEUE_SIZE;
}

// Returns all packets as a vector (for iteration/display)
vector<Packet> PacketQueue::getAll() const {
    vector<Packet> result;
    int index = front;
    for (int i = 0; i < count; ++i) {
        result.push_back(packets[index]);
        index = (index + 1) % MAX_QUEUE_SIZE;
    }
    return result;
}

// ---------------------- QUEUE OPERATIONS ----------------------
void PacketQueue::enqueue(const Packet& packet) {
    if (isFull()) {
        cout << "Queue full! Dropping packet " << packet.getID() << "\n";
        return;
    }
    rear = (rear + 1) % MAX_QUEUE_SIZE;
    packets[rear] = packet;
    count++;
}

Packet PacketQueue::dequeue() {
    if (isEmpty()) {
        cerr << "Queue empty! No packet to process.\n";
        return Packet();
    }
    Packet temp = packets[front];
    front = (front + 1) % MAX_QUEUE_SIZE;
    count--;
    return temp;
}

// Returns the number of packets currently in the queue
int PacketQueue::size() const {
    return count;
}

// Displays all packets in the queue
void PacketQueue::displayQueue() const {
    cout << "\n--- Current Packet Queue ---\n";
    for (int i = 0, j = front; i < count; i++, j = (j + 1) % MAX_QUEUE_SIZE)
        packets[j].display();
    cout << "-----------------------------\n";
}
