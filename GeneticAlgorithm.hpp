#pragma once
#include "VMPlacementProblem.hpp"
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>

class GeneticAlgorithm {
private:
    const VMPlacementProblem* problem;
    int populationSize;
    double mutationRate;
    int generations;
    
    int fitness(const std::vector<int>& chromosome) {
        return problem->calculateMakespan(chromosome);
    }
    
public:
    GeneticAlgorithm(int popSize = 50, double mutRate = 0.1, int gen = 100)
        : populationSize(popSize), mutationRate(mutRate), generations(gen) {
        srand(time(NULL));
    }
    
    std::vector<int> solve(const VMPlacementProblem& prob) {
        problem = &prob;
        
       
        std::vector<std::vector<int> > population(populationSize, 
            std::vector<int>(problem->vmSizes.size()));
        
        for (int i = 0; i < populationSize; i++) {
            for (size_t j = 0; j < population[i].size(); j++) {
                population[i][j] = rand() % problem->numPhysicalMachines;
            }
        }
        
        
        for (int gen = 0; gen < generations; gen++) {
            
            std::vector<int> fitnesses(populationSize);
            for (int i = 0; i < populationSize; i++) {
                fitnesses[i] = fitness(population[i]);
            }
            
            
            for (int i = 0; i < populationSize; i++) {
                for (int j = i + 1; j < populationSize; j++) {
                    if (fitnesses[i] > fitnesses[j]) {
                        std::swap(fitnesses[i], fitnesses[j]);
                        std::swap(population[i], population[j]);
                    }
                }
            }
            
            
            std::vector<std::vector<int> > newPopulation;
            
            
            newPopulation.push_back(population[0]);
            newPopulation.push_back(population[1]);
            
           
            while ((int)newPopulation.size() < populationSize) {
                int p1 = rand() % (populationSize / 2);
                int p2 = rand() % (populationSize / 2);
                
                
                std::vector<int> child(population[p1].size());
                int point = rand() % child.size();
                
                for (size_t i = 0; i < child.size(); i++) {
                    child[i] = (i < point) ? population[p1][i] : population[p2][i];
                }
                
                
                for (size_t i = 0; i < child.size(); i++) {
                    if ((rand() % 100) / 100.0 < mutationRate) {
                        child[i] = rand() % problem->numPhysicalMachines;
                    }
                }
                
                newPopulation.push_back(child);
            }
            
            population = newPopulation;
        }
        
        
        return population[0];
    }
};

inline void runGenetic(const VMPlacementProblem& problem) {
    GeneticAlgorithm ga(50, 0.1, 100);
    ga.solve(problem);
}