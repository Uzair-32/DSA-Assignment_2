#include <iostream>
#include <thread>
#include <chrono>
#include "../includes/PacketQueue.hpp"
#include "../includes/CaptureManager.hpp"
#include "../includes/Dissector.hpp"
#include "../includes/FilterManager.hpp"
#include "../includes/ReplayManager.hpp"
#include "../includes/DisplayManager.hpp"

void showMenu() {
    std::cout << "\n==============================\n";
    std::cout << "     NETWORK MONITOR MENU     \n";
    std::cout << "==============================\n";
    std::cout << "1. Start Packet Capture\n";
    std::cout << "2. Stop Capture\n";
    std::cout << "3. Show Captured Packets\n";
    std::cout << "4. Dissect Packets\n";
    std::cout << "5. Filter Packets by IP\n";
    std::cout << "6. Show Filtered Packets (with Delay)\n";
    std::cout << "7. Replay Packets (with Error Handling)\n";
    std::cout << "8. Exit\n";
    std::cout << "Enter your choice: ";
}

int main() {
    PacketQueue capturedQueue;
    PacketQueue filteredQueue;

    std::string iface = "eth0"; // or "wlan0" if on Wi-Fi
    CaptureManager captureManager(capturedQueue, iface);
    Dissector dissector;
    FilterManager filterManager;
    ReplayManager replayManager;
    DisplayManager displayManager;

    bool running = true;
    bool capturing = false;

    while (running) {
        showMenu();
        int choice;
        std::cin >> choice;

        switch (choice) {
            case 1: { // Start Capture
                if (capturing) {
                    std::cout << "Capture is already running!\n";
                    break;
                }
                if (!captureManager.startCapture()) {
                    std::cerr << "Failed to start capture (need root privileges?)\n";
                    break;
                }
                capturing = true;
                std::cout << "Capturing packets for 1 minute...\n";
                std::this_thread::sleep_for(std::chrono::minutes(1));
                captureManager.stopCapture();
                capturing = false;
                std::cout << "Capture stopped.\n";
                break;
            }

            case 2: { // Stop capture manually
                if (!capturing) {
                    std::cout << "No active capture to stop.\n";
                } else {
                    captureManager.stopCapture();
                    capturing = false;
                    std::cout << "Capture stopped manually.\n";
                }
                break;
            }

            case 3: { // Display captured packets
                if (capturedQueue.isEmpty()) {
                    std::cout << "No packets captured yet.\n";
                } else {
                    displayManager.showPacketList(capturedQueue);
                }
                break;
            }

            case 4: { // Dissect all captured packets
                if (capturedQueue.isEmpty()) {
                    std::cout << "No packets to dissect.\n";
                    break;
                }
                std::cout << "\nDissecting packets...\n";
                int total = capturedQueue.size();
                for (int i = 0; i < total; ++i) {
                    Packet pkt = capturedQueue.dequeue();
                    dissector.dissect(pkt);
                    capturedQueue.enqueue(pkt); // Put back
                }
                std::cout << "Dissection complete.\n";
                break;
            }

            case 5: { // Filter packets
                if (capturedQueue.isEmpty()) {
                    std::cout << "No packets available to filter.\n";
                    break;
                }
                std::string src, dst;
                std::cout << "Enter Source IP to filter: ";
                std::cin >> src;
                std::cout << "Enter Destination IP to filter: ";
                std::cin >> dst;

                filterManager.filterPackets(capturedQueue, filteredQueue, src, dst);
                std::cout << "Filtering complete. Use option 6 to view results.\n";
                break;
            }

            case 6: { // Show filtered packets with delay
                if (filteredQueue.isEmpty()) {
                    std::cout << "No filtered packets available.\n";
                } else {
                    displayManager.showFilteredPacketsWithDelay(filteredQueue);
                }
                break;
            }

            case 7: { // Replay with error handling
                if (filteredQueue.isEmpty()) {
                    std::cout << "No filtered packets to replay.\n";
                } else {
                    replayManager.replayPackets(filteredQueue);
                }
                break;
            }

            case 8: { // Exit
                if (capturing)
                    captureManager.stopCapture();
                std::cout << "Exiting system. Goodbye!\n";
                running = false;
                break;
            }

            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
        }
    }

    std::cout << "\nSystem Demonstration Complete ✅\n";
    return 0;
}
