#pragma once
#include <vector>

struct VirtualMachine {
    int id;
    int size;           // Resource demand
    double startTime;   // Arrival time
    double endTime;     // Departure time
    int assignedPM;     // -1 if not assigned
    
    VirtualMachine(int _id, int _size, double _start = 0, double _end = 100) 
        : id(_id), size(_size), startTime(_start), endTime(_end), assignedPM(-1) {}
    
    bool isActive(double currentTime) const {
        return currentTime >= startTime && currentTime <= endTime;
    }
    
    bool overlapsWith(const VirtualMachine& other) const {
        return !(this->endTime <= other.startTime || this->startTime >= other.endTime);
    }
};
