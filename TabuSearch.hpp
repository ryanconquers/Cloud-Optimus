#pragma once
#include "VMPlacementProblem.hpp"
#include <vector>
#include <algorithm>
#include <set>
#include <map>
#include <cstdlib>
#include <ctime>

class TabuSearch {
private:
    const VMPlacementProblem* problem;
    int tabuTenure;
    int maxIterations;
    std::map<std::vector<int>, int> tabuList;
    
    int getMakespan(const std::vector<int>& assignment) {
        return problem->calculateMakespan(assignment);
    }
    
    std::vector<int> getNeighbor(const std::vector<int>& current) {
        std::vector<int> neighbor = current;
        int vm1 = rand() % neighbor.size();
        int vm2 = rand() % neighbor.size();
        std::swap(neighbor[vm1], neighbor[vm2]);
        return neighbor;
    }
    
    bool isTabu(const std::vector<int>& solution, int iteration) {
        auto it = tabuList.find(solution);
        if (it == tabuList.end()) return false;
        return (iteration - it->second) < tabuTenure;
    }
    
public:
    TabuSearch(int tenure = 10, int maxIter = 100) 
        : tabuTenure(tenure), maxIterations(maxIter) {
        srand(time(NULL));
    }
    
    std::vector<int> solve(const VMPlacementProblem& prob) {
        problem = &prob;
        
        // Initial solution: greedy
        std::vector<int> best(problem->vmSizes.size());
        std::vector<int> pmLoads(problem->numPhysicalMachines, 0);
        
        for (size_t i = 0; i < problem->vmSizes.size(); i++) {
            int bestPM = 0;
            for (int pm = 1; pm < problem->numPhysicalMachines; pm++) {
                if (pmLoads[pm] < pmLoads[bestPM]) bestPM = pm;
            }
            best[i] = bestPM;
            pmLoads[bestPM] += problem->vmSizes[i];
        }
        
        std::vector<int> current = best;
        int bestMakespan = getMakespan(best);
        
        // Tabu Search loop
        for (int iter = 0; iter < maxIterations; iter++) {
            std::vector<int> bestNeighbor;
            int bestNeighborMakespan = INT_MAX;
            
            // Generate neighbors
            for (int i = 0; i < 20; i++) {
                std::vector<int> neighbor = getNeighbor(current);
                int neighborMakespan = getMakespan(neighbor);
                
                if (neighborMakespan < bestNeighborMakespan && !isTabu(neighbor, iter)) {
                    bestNeighborMakespan = neighborMakespan;
                    bestNeighbor = neighbor;
                }
            }
            
            if (!bestNeighbor.empty()) {
                current = bestNeighbor;
                tabuList[current] = iter;
                
                if (bestNeighborMakespan < bestMakespan) {
                    bestMakespan = bestNeighborMakespan;
                    best = current;
                }
            }
        }
        
        return best;
    }
};

inline void runTabuSearch(const VMPlacementProblem& problem) {
    TabuSearch ts(10, 100);
    ts.solve(problem);
}
