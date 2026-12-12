#pragma once
#include "VMPlacementProblem.hpp"
#include <vector>
#include <queue>
#include <algorithm>
#include <cstdlib>
#include <ctime>

struct GaleShapleyVMPlacement {
    static std::vector<int> schedule(const VMPlacementProblem& problem) {
        int numVMs = problem.vmSizes.size();
        int numPM = problem.numPhysicalMachines;
        srand(time(NULL));
        std::vector<std::vector<int> > vmPrefs(numVMs, std::vector<int>(numPM));

        for (int vm = 0; vm < numVMs; vm++) {
            for (int pm = 0; pm < numPM; pm++) {
                vmPrefs[vm][pm] = pm;
            }
            
            for (int i = numPM - 1; i > 0; i--) {
                int j = rand() % (i + 1);
                std::swap(vmPrefs[vm][i], vmPrefs[vm][j]);
            }
        }
        
        std::vector<std::pair<int, int> > vmSizesOrdered;
        for (int vm = 0; vm < numVMs; vm++) {
            vmSizesOrdered.push_back(std::make_pair(problem.vmSizes[vm], vm));
        }
        
        for (size_t i = 0; i < vmSizesOrdered.size(); i++) {
            for (size_t j = i + 1; j < vmSizesOrdered.size(); j++) {
                if (vmSizesOrdered[i].first < vmSizesOrdered[j].first) {
                    std::swap(vmSizesOrdered[i], vmSizesOrdered[j]);
                }
            }
        }
        
        std::vector<int> vmMatch(numVMs, -1);
        std::vector<int> pmMatch(numPM, -1);
        std::vector<int> vmNextProposal(numVMs, 0);
        std::queue<int> freeVMs;
        
        for (int vm = 0; vm < numVMs; vm++) {
            freeVMs.push(vm);
        }
        
        while (!freeVMs.empty()) {
            int vm = freeVMs.front(); 
            freeVMs.pop();
            
            if (vmNextProposal[vm] >= numPM) continue;
            
            int pm = vmPrefs[vm][vmNextProposal[vm]++];
            
            if (pmMatch[pm] == -1) {
                vmMatch[vm] = pm;
                pmMatch[pm] = vm;
            } else {
                
                freeVMs.push(vm);
            }
        }
        
        for (int vm = 0; vm < numVMs; vm++) {
            if (vmMatch[vm] == -1) {
                vmMatch[vm] = vm % numPM;
            }
        }
        
        return vmMatch;
    }
};

inline void runGaleShapley(const VMPlacementProblem& problem) {
    GaleShapleyVMPlacement::schedule(problem);
}