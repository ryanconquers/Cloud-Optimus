#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <climits>
#include <map>
#include <queue>
using namespace std;
using namespace std::chrono;

// ============================================
// RESEARCH-INTEGRATED SUPERIOR HYBRID
// Papers Applied:
// 1. Beloglazov (Energy-Aware Power States)
// 2. Koubaa (Tabu Search)
// 3. Usmania (VM Migration & Consolidation)
// 4. Lopez Pires (Multi-Objective Optimization)
// ============================================

class ResearchHybrid {
private:
    int numVMs, numPMs;
    vector<int> vmSizes;
    vector<int> bestAssignment;
    vector<int> bestLoads;
    double bestScore;
    int bestMakespan;
    
    // PAPER 1: Energy-Aware Power States (Beloglazov)
    double powerIdle = 150;      // Watts when idle
    double powerPeak = 300;      // Watts at peak load
    double powerSleep = 20;      // Watts in sleep mode
    int maxCapacity = 100;
    
    double calculateEnergy(vector<int>& loads) {
        double total = 0;
        int activeServers = 0;
        
        for (int i = 0; i < numPMs; i++) {
            double util = (double)loads[i] / maxCapacity;
            if (util == 0) {
                total += powerSleep;           // Sleep mode
            } else if (util < 0.3) {
                total += powerIdle * 0.5;      // Idle mode
                activeServers++;
            } else {
                total += powerIdle + (powerPeak - powerIdle) * util;  // Active mode
                activeServers++;
            }
        }
        return total;
    }
    
    // PAPER 4: Multi-Objective Scoring (Lopez Pires)
    double calculateScore(vector<int>& loads) {
        int makespan = *max_element(loads.begin(), loads.end());
        double energy = calculateEnergy(loads);
        
        // Load balance (lower variance = better)
        double avg = 0;
        for (int l : loads) avg += l;
        avg /= numPMs;
        double variance = 0;
        for (int l : loads) variance += pow(l - avg, 2);
        double balance = variance / numPMs;
        
        // Resource utilization
        int totalCap = numPMs * maxCapacity;
        int totalUsed = 0;
        for (int l : loads) totalUsed += l;
        double utilization = (double)totalUsed / totalCap;
        
        // Weighted multi-objective score (lower is better)
        return (makespan / 100.0) * 0.35 +
               (energy / 1000.0) * 0.35 +
               (balance / 500.0) * 0.20 +
               ((1 - utilization)) * 0.10;
    }
    
    // PAPER 2: Tabu Search (Koubaa)
    vector<int> tabuSearch(vector<int>& initialAssign) {
        map<vector<int>, int> tabuList;
        int tabuTenure = 8;
        vector<int> bestAssign = initialAssign;
        
        vector<int> loads(numPMs, 0);
        for (int i = 0; i < numVMs; i++) loads[bestAssign[i]] += vmSizes[i];
        double bestScore = calculateScore(loads);
        
        for (int iter = 0; iter < 100; iter++) {
            vector<int> neighbor = bestAssign;
            int vm1 = rand() % numVMs;
            int vm2 = rand() % numVMs;
            swap(neighbor[vm1], neighbor[vm2]);
            
            vector<int> neighborLoads(numPMs, 0);
            for (int i = 0; i < numVMs; i++) neighborLoads[neighbor[i]] += vmSizes[i];
            double neighborScore = calculateScore(neighborLoads);
            
            if (tabuList.find(neighbor) == tabuList.end() && neighborScore < bestScore) {
                bestAssign = neighbor;
                bestScore = neighborScore;
                tabuList[neighbor] = iter + tabuTenure;
            }
        }
        return bestAssign;
    }
    
    // PAPER 3: VM Migration & Consolidation (Usmania)
    void migrateAndConsolidate(vector<int>& assign, vector<int>& loads) {
        bool migrated = true;
        int iterations = 0;
        
        while (migrated && iterations < 20) {
            migrated = false;
            
            // Find overloaded and underloaded PMs
            int maxLoad = 0, minLoad = INT_MAX;
            int maxPM = 0, minPM = 0;
            
            for (int i = 0; i < numPMs; i++) {
                if (loads[i] > maxLoad) { maxLoad = loads[i]; maxPM = i; }
                if (loads[i] < minLoad) { minLoad = loads[i]; minPM = i; }
            }
            
            // If imbalance > 20%, migrate
            if (maxLoad - minLoad > 20) {
                for (int i = 0; i < numVMs; i++) {
                    if (assign[i] == maxPM) {
                        int oldPM = assign[i];
                        assign[i] = minPM;
                        loads[maxPM] -= vmSizes[i];
                        loads[minPM] += vmSizes[i];
                        migrated = true;
                        break;
                    }
                }
            } else {
                break;
            }
            iterations++;
        }
    }
    
    // Graham Algorithm (Baseline)
    vector<int> graham() {
        vector<int> assign(numVMs, -1);
        vector<int> loads(numPMs, 0);
        vector<int> indices(numVMs);
        for (int i = 0; i < numVMs; i++) indices[i] = i;
        
        for (int i = 0; i < numVMs; i++)
            for (int j = i+1; j < numVMs; j++)
                if (vmSizes[indices[i]] < vmSizes[indices[j]]) 
                    swap(indices[i], indices[j]);
        
        for (int idx = 0; idx < numVMs; idx++) {
            int vm = indices[idx];
            int best = 0;
            for (int pm = 1; pm < numPMs; pm++)
                if (loads[pm] < loads[best]) best = pm;
            assign[vm] = best;
            loads[best] += vmSizes[vm];
        }
        return assign;
    }
    
    // Genetic Algorithm
    vector<int> genetic() {
        int popSize = 30, generations = 50;
        vector<vector<int>> pop(popSize, vector<int>(numVMs));
        
        for (int i = 0; i < popSize; i++)
            for (int j = 0; j < numVMs; j++)
                pop[i][j] = rand() % numPMs;
        
        for (int g = 0; g < generations; g++) {
            vector<pair<int, vector<int>>> scored;
            for (int i = 0; i < popSize; i++) {
                vector<int> loads(numPMs, 0);
                for (int j = 0; j < numVMs; j++) loads[pop[i][j]] += vmSizes[j];
                scored.push_back({*max_element(loads.begin(), loads.end()), pop[i]});
            }
            sort(scored.begin(), scored.end());
            
            vector<vector<int>> newPop;
            for (int i = 0; i < popSize/2; i++) newPop.push_back(scored[i].second);
            
            while (newPop.size() < popSize) {
                int p1 = rand() % (popSize/2);
                int p2 = rand() % (popSize/2);
                vector<int> child = newPop[p1];
                int point = rand() % numVMs;
                for (int i = point; i < numVMs; i++) child[i] = newPop[p2][i];
                if ((rand() % 100) < 10) child[rand() % numVMs] = rand() % numPMs;
                newPop.push_back(child);
            }
            pop = newPop;
        }
        return pop[0];
    }
    
public:
    void solve() {
        cout << "\n========================================\n";
        cout << "  RESEARCH-INTEGRATED SUPERIOR HYBRID\n";
        cout << "========================================\n";
        
        cout << "\nResearch Papers Applied:\n";
        cout << "  1. Beloglazov (Energy-Aware Power States)\n";
        cout << "  2. Koubaa (Tabu Search)\n";
        cout << "  3. Usmania (VM Migration & Consolidation)\n";
        cout << "  4. Lopez Pires (Multi-Objective Optimization)\n";
        
        // ============================================
        // RUN BASELINE (Graham without research features)
        // ============================================
        cout << "\n========================================\n";
        cout << "BASELINE: Graham Algorithm (No Research Features)\n";
        cout << "========================================\n";
        
        vector<int> baselineAssign = graham();
        vector<int> baselineLoads(numPMs, 0);
        for (int i = 0; i < numVMs; i++) baselineLoads[baselineAssign[i]] += vmSizes[i];
        
        int baselineMakespan = *max_element(baselineLoads.begin(), baselineLoads.end());
        double baselineEnergy = calculateEnergy(baselineLoads);
        double baselineScore = calculateScore(baselineLoads);
        
        cout << "Makespan: " << baselineMakespan << "\n";
        cout << "Energy: " << baselineEnergy << " Watts\n";
        cout << "Multi-Objective Score: " << baselineScore << "\n";
        
        // ============================================
        // APPLY RESEARCH FEATURES STEP BY STEP
        // ============================================
        
        // Step 1: Start with Graham
        bestAssignment = baselineAssign;
        bestLoads = baselineLoads;
        bestScore = baselineScore;
        bestMakespan = baselineMakespan;
        
        // Step 2: Apply Tabu Search (Paper 2)
        cout << "\n========================================\n";
        cout << "AFTER PAPER 2: Tabu Search (Koubaa)\n";
        cout << "========================================\n";
        
        vector<int> afterTabu = tabuSearch(bestAssignment);
        vector<int> afterTabuLoads(numPMs, 0);
        for (int i = 0; i < numVMs; i++) afterTabuLoads[afterTabu[i]] += vmSizes[i];
        
        int tabuMakespan = *max_element(afterTabuLoads.begin(), afterTabuLoads.end());
        double tabuEnergy = calculateEnergy(afterTabuLoads);
        double tabuScore = calculateScore(afterTabuLoads);
        
        cout << "Makespan: " << tabuMakespan << " (Improvement: " << (baselineMakespan - tabuMakespan) << ")\n";
        cout << "Energy: " << tabuEnergy << " Watts (Improvement: " << (baselineEnergy - tabuEnergy) << " W)\n";
        cout << "Score: " << tabuScore << " (Improvement: " << (baselineScore - tabuScore) * 100 << "%)\n";
        
        bestAssignment = afterTabu;
        bestLoads = afterTabuLoads;
        bestScore = tabuScore;
        bestMakespan = tabuMakespan;
        
        // Step 3: Apply VM Migration (Paper 3)
        cout << "\n========================================\n";
        cout << "AFTER PAPER 3: VM Migration (Usmania)\n";
        cout << "========================================\n";
        
        migrateAndConsolidate(bestAssignment, bestLoads);
        
        int migrationMakespan = *max_element(bestLoads.begin(), bestLoads.end());
        double migrationEnergy = calculateEnergy(bestLoads);
        double migrationScore = calculateScore(bestLoads);
        
        cout << "Makespan: " << migrationMakespan << " (Improvement: " << (tabuMakespan - migrationMakespan) << ")\n";
        cout << "Energy: " << migrationEnergy << " Watts (Improvement: " << (tabuEnergy - migrationEnergy) << " W)\n";
        cout << "Score: " << migrationScore << " (Improvement: " << (tabuScore - migrationScore) * 100 << "%)\n";
        
        // Step 4: Compare with Genetic Algorithm
        cout << "\n========================================\n";
        cout << "COMPARISON: Genetic Algorithm\n";
        cout << "========================================\n";
        
        vector<int> geneticAssign = genetic();
        vector<int> geneticLoads(numPMs, 0);
        for (int i = 0; i < numVMs; i++) geneticLoads[geneticAssign[i]] += vmSizes[i];
        
        int geneticMakespan = *max_element(geneticLoads.begin(), geneticLoads.end());
        double geneticEnergy = calculateEnergy(geneticLoads);
        double geneticScore = calculateScore(geneticLoads);
        
        cout << "Makespan: " << geneticMakespan << "\n";
        cout << "Energy: " << geneticEnergy << " Watts\n";
        cout << "Score: " << geneticScore << "\n";
        
        // Step 5: Take best of Research Hybrid vs Genetic
        if (geneticScore < bestScore) {
            bestAssignment = geneticAssign;
            bestLoads = geneticLoads;
            bestScore = geneticScore;
            bestMakespan = geneticMakespan;
            cout << "\n✓ Genetic Algorithm produced better results!\n";
        }
        
        // ============================================
        // FINAL RESULTS
        // ============================================
        cout << "\n========================================\n";
        cout << "         FINAL RESULTS\n";
        cout << "  (Research-Integrated Superior Hybrid)\n";
        cout << "========================================\n";
        
        double finalEnergy = calculateEnergy(bestLoads);
        
        cout << "\nMakespan: " << bestMakespan << "\n";
        cout << "Energy: " << finalEnergy << " Watts\n";
        cout << "Multi-Objective Score: " << bestScore << "\n";
        
        // Calculate total improvements
        double energyImprovement = ((baselineEnergy - finalEnergy) / baselineEnergy) * 100;
        double scoreImprovement = ((baselineScore - bestScore) / baselineScore) * 100;
        
        cout << "\n========================================\n";
        cout << "     TOTAL IMPROVEMENT OVER BASELINE\n";
        cout << "========================================\n";
        cout << "Energy Reduction: " << energyImprovement << "%\n";
        cout << "Score Improvement: " << scoreImprovement << "%\n";
        
        cout << "\nVM Placements:\n";
        for (int i = 0; i < numVMs; i++) {
            cout << "  VM" << i << " (" << vmSizes[i] << ") -> PM" << bestAssignment[i] << "\n";
        }
        
        cout << "\nPM Loads: ";
        for (int i = 0; i < numPMs; i++) 
            cout << "PM" << i << ":" << bestLoads[i] << " ";
        cout << "\n";
        
        // Theoretical minimum
        int totalSum = 0;
        for (int s : vmSizes) totalSum += s;
        int theoreticalMin = (totalSum + numPMs - 1) / numPMs;
        
        if (bestMakespan == theoreticalMin) {
            cout << "\n✓ OPTIMAL MAKESPAN ACHIEVED!\n";
        }
    }
    
    void setInput(int pms, vector<int> sizes) {
        numPMs = pms;
        vmSizes = sizes;
        numVMs = sizes.size();
    }
};

int main() {
    srand(time(NULL));
    int numVMs, numPMs;
    
    cout << "Enter number of Virtual Machines: ";
    cin >> numVMs;
    cout << "Enter number of Physical Machines: ";
    cin >> numPMs;
    
    vector<int> vmSizes(numVMs);
    cout << "Enter " << numVMs << " VM sizes: ";
    for (int i = 0; i < numVMs; i++) cin >> vmSizes[i];
    
    cout << "\nVM Sizes: ";
    for (int i = 0; i < numVMs; i++) cout << vmSizes[i] << " ";
    cout << "\n";
    
    auto start = high_resolution_clock::now();
    
    ResearchHybrid hybrid;
    hybrid.setInput(numPMs, vmSizes);
    hybrid.solve();
    
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);
    
    cout << "\nTotal Runtime: " << duration.count() << " microseconds\n";
    
    return 0;
}