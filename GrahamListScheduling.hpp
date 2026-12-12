#pragma once
#include "VMPlacementProblem.hpp"
#include <vector>
#include <algorithm>

struct GrahamListScheduling {
    static std::vector<int> schedule(const VMPlacementProblem& problem) {
        int numPM = problem.numPhysicalMachines;
        std::vector<int> pmLoads(numPM, 0);
        std::vector<int> assignment(problem.vmSizes.size(), -1);
        
        std::vector<int> vmIndices(problem.vmSizes.size());
        for (size_t i = 0; i < vmIndices.size(); i++) vmIndices[i] = i;
        
        for (size_t i = 0; i < vmIndices.size(); i++) {
            for (size_t j = i + 1; j < vmIndices.size(); j++) {
                if (problem.vmSizes[vmIndices[i]] < problem.vmSizes[vmIndices[j]]) {
                    std::swap(vmIndices[i], vmIndices[j]);
                }
            }
        }
        
        for (size_t idx = 0; idx < vmIndices.size(); idx++) {
            int vmIdx = vmIndices[idx];
            int bestPM = 0;
            for (int pm = 1; pm < numPM; pm++) {
                if (pmLoads[pm] < pmLoads[bestPM]) {
                    bestPM = pm;
                }
            }
            assignment[vmIdx] = bestPM;
            pmLoads[bestPM] += problem.vmSizes[vmIdx];
        }
        
        return assignment;
    }
};

inline void runGraham(const VMPlacementProblem& problem) {
    GrahamListScheduling::schedule(problem);
}