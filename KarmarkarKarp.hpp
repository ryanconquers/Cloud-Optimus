#pragma once
#include "VMPlacementProblem.hpp"
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <cmath>

struct KarmarkarKarp {
    static std::vector<int> schedule(const VMPlacementProblem& problem) {
        int numPM = problem.numPhysicalMachines;
        std::vector<int> vmSizes = problem.vmSizes;
        
        
        std::sort(vmSizes.begin(), vmSizes.end(), std::greater<int>());
        
        std::vector<int> pmLoads(numPM, 0);
        std::vector<int> assignment(problem.vmSizes.size(), -1);
        
        
        for (size_t i = 0; i < vmSizes.size(); i++) {
            int bestPM = 0;
            for (int pm = 1; pm < numPM; pm++) {
                if (pmLoads[pm] < pmLoads[bestPM]) {
                    bestPM = pm;
                }
            }
            
            int originalIdx = -1;
            for (size_t j = 0; j < problem.vmSizes.size(); j++) {
                if (problem.vmSizes[j] == vmSizes[i] && assignment[j] == -1) {
                    originalIdx = j;
                    break;
                }
            }
            if (originalIdx != -1) {
                assignment[originalIdx] = bestPM;
                pmLoads[bestPM] += vmSizes[i];
            }
        }
        
        return assignment;
    }
};

inline void runKarmarkar(const VMPlacementProblem& problem) {
    KarmarkarKarp::schedule(problem);
}
