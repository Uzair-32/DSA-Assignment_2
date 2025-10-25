#include "../includes/Packet.hpp"
#include <iostream>
#include <iomanip>
#include <ctime>

using namespace std;

// ---------------------- CONSTRUCTORS ----------------------
Packet::Packet() : id(0), timestamp(time(nullptr)), size(0) {}

Packet::Packet(int id, const string& src, const string& dst,
               const vector<unsigned char>& data)
    : id(id), srcIP(src), dstIP(dst), rawData(data),
      timestamp(time(nullptr)), size(data.size()) {}

Packet::Packet(int id, const unsigned char* data, size_t dataSize)
    : id(id),
      timestamp(time(nullptr)),
      size(dataSize) {
    // Copy raw bytes into vector
    rawData.assign(data, data + dataSize);
}

// ---------------------- GETTERS ----------------------
int Packet::getID() const { return id; }
string Packet::getSrcIP() const { return srcIP; }
string Packet::getDestIP() const { return dstIP; }
time_t Packet::getTimestamp() const { return timestamp; }
const vector<unsigned char>& Packet::getRawData() const { return rawData; }
const vector<string>& Packet::getLayers() const { return layers; }
size_t Packet::getSize() const { return size; }

// Return raw byte buffer pointer
const unsigned char* Packet::getData() const { return rawData.data(); }

// ---------------------- OTHER METHODS ----------------------
void Packet::addLayer(const string& layer) { layers.push_back(layer); }

void Packet::setRawData(const vector<unsigned char>& data) {
    rawData = data;
    size = data.size();
}

// Display packet summary
void Packet::display() const {
    cout << "Packet ID: " << id
         << " | Src: " << srcIP
         << " | Dst: " << dstIP
         << " | Size: " << size
         << " bytes | Time: " << put_time(localtime(&timestamp), "%H:%M:%S")
         << endl;
}
