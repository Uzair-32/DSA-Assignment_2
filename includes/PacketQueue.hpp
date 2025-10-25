#ifndef QUEUE_HPP
#define QUEUE_HPP

// ---------------------- HEADER FILES ----------------------
#include "Packet.hpp"   // For Packet class
#include <iostream>     // For console output
#include <vector>       // For returning all packets as a vector

// ---------------------- NAMESPACE ----------------------
using namespace std;

// ---------------------- MACROS ----------------------
#define MAX_QUEUE_SIZE 1000  // Maximum number of packets the queue can hold

// ---------------------- CLASS DEFINITION ----------------------
/*
 * The PacketQueue class implements a simple fixed-size circular queue
 * for storing network packets. It provides thread-unsafe basic queue
 * operations such as enqueue, dequeue, and checking queue state.
 */
class PacketQueue {
private:
    Packet packets[MAX_QUEUE_SIZE];  // Array to store packets
    int front;                       // Index of the front packet
    int rear;                        // Index of the rear packet
    int count;                       // Number of packets currently in the queue

public:
    // Constructor: initializes an empty queue
    PacketQueue();

    // Returns true if the queue is empty
    bool isEmpty() const;

    // Returns true if the queue is full
    bool isFull() const;

    // Adds a packet to the rear of the queue
    void enqueue(const Packet& packet);

    // Removes and returns the packet at the front of the queue
    Packet dequeue();

    // Returns the current number of packets in the queue
    int size() const;

    // Displays all packets in the queue (for debugging)
    void displayQueue() const;

    // Returns all packets in the queue as a vector
    vector<Packet> getAll() const;
};

#endif // QUEUE_HPP
