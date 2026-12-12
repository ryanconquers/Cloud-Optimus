#pragma once
#include <vector>
#include <algorithm>
#include <numeric>
#include <climits>

struct ObjectiveWeights {
    double makespanWeight = 0.4;
    double energyWeight = 0.2;
    double balanceWeight = 0.2;
    double migrationWeight = 0.1;
    double utilizationWeight = 0.1;
};

struct VMPlacementProblem {
    std::vector<int> vmSizes;
    int numPhysicalMachines;
    ObjectiveWeights weights;
    
    VMPlacementProblem(const std::vector<int>& vms, int pmCount) 
        : vmSizes(vms), numPhysicalMachines(pmCount) {}
    
    int calculateMakespan(const std::vector<int>& assignment) const {
        std::vector<int> loads(numPhysicalMachines, 0);
        for (size_t i = 0; i < assignment.size(); i++) {
            if (assignment[i] >= 0 && assignment[i] < numPhysicalMachines) {
                loads[assignment[i]] += vmSizes[i];
            }
        }
        int maxLoad = 0;
        for (size_t i = 0; i < loads.size(); i++) {
            if (loads[i] > maxLoad) maxLoad = loads[i];
        }
        return maxLoad;
    }
    
    // Calculate load balance (lower is better - more balanced)
    double calculateLoadBalance(const std::vector<int>& assignment) const {
        std::vector<int> loads(numPhysicalMachines, 0);
        for (size_t i = 0; i < assignment.size(); i++) {
            if (assignment[i] >= 0 && assignment[i] < numPhysicalMachines) {
                loads[assignment[i]] += vmSizes[i];
            }
        }
        
        double avg = 0;
        for (int load : loads) avg += load;
        avg /= numPhysicalMachines;
        
        double variance = 0;
        for (int load : loads) {
            variance += (load - avg) * (load - avg);
        }
        
        return variance / numPhysicalMachines;
    }
    
    // Calculate server utilization (higher is better)
    double calculateUtilization(const std::vector<int>& assignment) const {
        int totalLoad = 0;
        for (size_t i = 0; i < assignment.size(); i++) {
            totalLoad += vmSizes[i];
        }
        
        int totalCapacity = 0;
        // Assuming each PM has capacity = sum of all VMs (simplified)
        // In real scenario, each PM has its own capacity
        totalCapacity = numPhysicalMachines * 100; // Assuming capacity 100 per PM
        
        return (double)totalLoad / totalCapacity;
    }
    
    // Multi-objective score (lower is better)
    double calculateMultiObjectiveScore(const std::vector<int>& assignment) const {
        int makespan = calculateMakespan(assignment);
        double balance = calculateLoadBalance(assignment);
        double utilization = calculateUtilization(assignment);
        
        // Normalize (simplified)
        double normalizedMakespan = makespan / 100.0;
        double normalizedBalance = balance / 500.0;
        double normalizedUtilization = (1 - utilization); // Lower utilization is worse
        
        double score = weights.makespanWeight * normalizedMakespan +
                      weights.balanceWeight * normalizedBalance +
                      weights.utilizationWeight * normalizedUtilization;
        
        return score;
    }
    
    bool isValidAssignment(const std::vector<int>& assignment) const {
        if (assignment.size() != vmSizes.size()) return false;
        for (size_t i = 0; i < assignment.size(); i++) {
            if (assignment[i] < 0 || assignment[i] >= numPhysicalMachines) return false;
        }
        return true;
    }
};
