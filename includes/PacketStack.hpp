#ifndef PACKETSTACK_HPP
#define PACKETSTACK_HPP

// ---------------------- HEADER FILES ----------------------
#include <string>   // For storing layer names
#include <iostream> // For error output

// ---------------------- NAMESPACE ----------------------
using namespace std;

// ---------------------- MACROS ----------------------
#define MAX_STACK_SIZE 10  // Maximum number of protocol layers in the stack

// ---------------------- CLASS DEFINITION ----------------------
/*
 * The PacketStack class implements a simple fixed-size stack
 * to store protocol layer names for a single packet.
 * It supports standard stack operations: push, pop, peek, and isEmpty.
 */
class PacketStack {
private:
    string layers[MAX_STACK_SIZE];  // Array to hold layer names
    int top;                        // Index of the top element (-1 if empty)

public:
    // Constructor: initializes the stack as empty
    PacketStack() : top(-1) {}

    /*
     * Pushes a layer name onto the stack.
     * Returns true if successful, false if stack is full.
     */
    bool push(const string &layer) {
        if (top >= MAX_STACK_SIZE - 1) {
            cerr << "Stack overflow\n";
            return false;
        }
        layers[++top] = layer;
        return true;
    }

    /*
     * Pops the top layer from the stack.
     * Returns the layer name, or empty string if stack is empty.
     */
    string pop() {
        if (top < 0) {
            cerr << "Stack underflow\n";
            return "";
        }
        return layers[top--];
    }

    /*
     * Peeks at the top layer without removing it.
     * Returns the layer name, or "Empty" if stack is empty.
     */
    string peek() const {
        return (top >= 0) ? layers[top] : "Empty";
    }

    // Returns true if the stack is empty
    bool isEmpty() const { return top < 0; }
};

#endif // PACKETSTACK_HPP
