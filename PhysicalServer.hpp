#pragma once
#include "VirtualMachine.hpp"
#include <vector>

enum PowerState { POWER_ACTIVE, POWER_IDLE, POWER_SLEEP, POWER_OFF };

class PhysicalServer {
public:
    int id;
    int capacity;
    std::vector<VirtualMachine*> assignedVMs;
    PowerState state;
    
    // Power consumption (Watts)
    double powerIdle = 150;
    double powerPeak = 300;
    double powerSleep = 20;
    double powerOff = 0;
    
    PhysicalServer(int _id, int _capacity) : id(_id), capacity(_capacity), state(POWER_OFF) {}
    
    double calculatePower(double utilization) {
        switch(state) {
            case POWER_OFF: return powerOff;
            case POWER_SLEEP: return powerSleep;
            case POWER_IDLE: return powerIdle;
            case POWER_ACTIVE: return powerIdle + (powerPeak - powerIdle) * utilization;
        }
        return powerIdle;
    }
    
    double getCurrentUtilization() {
        int used = 0;
        for (auto vm : assignedVMs) used += vm->size;
        return (double)used / capacity;
    }
    
    bool canPlace(VirtualMachine* vm) {
        int used = 0;
        for (auto v : assignedVMs) used += v->size;
        return (used + vm->size) <= capacity;
    }
    
    void placeVM(VirtualMachine* vm) {
        assignedVMs.push_back(vm);
        vm->assignedPM = id;
    }
    
    void removeVM(VirtualMachine* vm) {
        for (auto it = assignedVMs.begin(); it != assignedVMs.end(); ++it) {
            if ((*it)->id == vm->id) {
                assignedVMs.erase(it);
                break;
            }
        }
    }
    
    void updatePowerState() {
        if (assignedVMs.empty()) {
            state = POWER_SLEEP;
        } else {
            state = POWER_ACTIVE;
        }
    }
    
    double getEnergyConsumption(double timeDelta) {
        double utilization = getCurrentUtilization();
        double power = calculatePower(utilization);
        return power * timeDelta;  // Energy = Power × Time
    }
};
