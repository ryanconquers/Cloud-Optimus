#pragma once
#include "VMPlacementProblem.hpp"
#include <vector>
#include <algorithm>
#include <climits>

class BranchAndBound {
private:
    const VMPlacementProblem* problem;
    std::vector<int> bestAssignment;
    int bestMakespan;
    std::vector<int> currentLoads;
    std::vector<int> currentAssignment;
    
    int lowerBound(int vmIndex) {
        int totalRemaining = 0;
        for (size_t i = vmIndex; i < problem->vmSizes.size(); i++) {
            totalRemaining += problem->vmSizes[i];
        }
        
        int maxLoad = 0;
        for (size_t i = 0; i < currentLoads.size(); i++) {
            if (currentLoads[i] > maxLoad) maxLoad = currentLoads[i];
        }
        
        int totalCurrent = 0;
        for (size_t i = 0; i < currentLoads.size(); i++) {
            totalCurrent += currentLoads[i];
        }
        int avgLoad = (totalCurrent + totalRemaining) / problem->numPhysicalMachines;
        
        return std::max(maxLoad, avgLoad);
    }
    
    void backtrack(int vmIndex) {
        if (vmIndex == (int)problem->vmSizes.size()) {
            int makespan = 0;
            for (size_t i = 0; i < currentLoads.size(); i++) {
                if (currentLoads[i] > makespan) makespan = currentLoads[i];
            }
            if (makespan < bestMakespan) {
                bestMakespan = makespan;
                bestAssignment = currentAssignment;
            }
            return;
        }
        
        if (lowerBound(vmIndex) >= bestMakespan) {
            return;
        }
        
        int vmSize = problem->vmSizes[vmIndex];
        
        for (int pm = 0; pm < problem->numPhysicalMachines; pm++) {
            
            bool isEmptyPM = (currentLoads[pm] == 0);
            bool placedOnEmpty = false;
            for (int p = 0; p < pm; p++) {
                if (currentLoads[p] == 0) {
                    placedOnEmpty = true;
                    break;
                }
            }
            if (isEmptyPM && placedOnEmpty) continue;
            
            currentLoads[pm] += vmSize;
            currentAssignment[vmIndex] = pm;
            backtrack(vmIndex + 1);
            currentLoads[pm] -= vmSize;
        }
    }
    
public:
    std::vector<int> solve(const VMPlacementProblem& prob) {
        problem = &prob;
        bestMakespan = INT_MAX;
        currentLoads.assign(problem->numPhysicalMachines, 0);
        currentAssignment.resize(problem->vmSizes.size(), -1);
        bestAssignment.resize(problem->vmSizes.size(), -1);
        
        backtrack(0);
        return bestAssignment;
    }
};

inline void runBranchAndBound(const VMPlacementProblem& problem) {
    BranchAndBound solver;
    solver.solve(problem);
}