#pragma once
#include "PhysicalServer.hpp"
#include "VirtualMachine.hpp"
#include <vector>
#include <algorithm>

class Datacenter {
private:
    std::vector<PhysicalServer> servers;
    std::vector<VirtualMachine> vms;
    double totalEnergy;
    double currentTime;
    
public:
    Datacenter(int numServers, int serverCapacity) {
        for (int i = 0; i < numServers; i++) {
            servers.push_back(PhysicalServer(i, serverCapacity));
        }
        totalEnergy = 0;
        currentTime = 0;
    }
    
    void addVM(VirtualMachine vm) {
        vms.push_back(vm);
    }
    
    double getTotalUtilization() {
        double total = 0;
        for (auto& server : servers) {
            total += server.getCurrentUtilization();
        }
        return total / servers.size();
    }
    
    int getActiveServerCount() {
        int count = 0;
        for (auto& server : servers) {
            if (!server.assignedVMs.empty()) count++;
        }
        return count;
    }
    
    // Consolidation: Move VMs to reduce active servers
    void consolidateVMs() {
        // Find servers with low utilization (< 30%)
        std::vector<int> lowUtilServers;
        for (size_t i = 0; i < servers.size(); i++) {
            if (servers[i].getCurrentUtilization() < 0.3 && !servers[i].assignedVMs.empty()) {
                lowUtilServers.push_back(i);
            }
        }
        
        // Migrate VMs from low-utilization servers
        for (int serverIdx : lowUtilServers) {
            std::vector<VirtualMachine*> vmsToMove = servers[serverIdx].assignedVMs;
            
            for (auto* vm : vmsToMove) {
                // Find a better server
                for (size_t targetIdx = 0; targetIdx < servers.size(); targetIdx++) {
                    if (targetIdx != (size_t)serverIdx && servers[targetIdx].canPlace(vm)) {
                        servers[serverIdx].removeVM(vm);
                        servers[targetIdx].placeVM(vm);
                        break;
                    }
                }
            }
        }
        
        // Update power states
        for (auto& server : servers) {
            server.updatePowerState();
        }
    }
    
    void simulateTimeStep(double deltaTime) {
        currentTime += deltaTime;
        
        // Calculate energy consumption
        for (auto& server : servers) {
            totalEnergy += server.getEnergyConsumption(deltaTime);
        }
        
        // Periodically consolidate (every 10 time units)
        if ((int)currentTime % 10 == 0) {
            consolidateVMs();
        }
    }
    
    double getTotalEnergy() { return totalEnergy; }
    double getCurrentTime() { return currentTime; }
};
