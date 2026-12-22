#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <climits>
#include <sstream>
#include <cstring>

using namespace std;

#include "VMPlacementProblem.hpp"
#include "GrahamListScheduling.hpp"
#include "GaleShapley.hpp"
#include "KarmarkarKarp.hpp"
#include "BranchAndBound.hpp"
#include "GeneticAlgorithm.hpp"

vector<int> parseVMSizes(string input, int defaultCount) {
    vector<int> sizes;
    
    if (input.empty() || input == "") {
        srand((unsigned int)time(NULL));
        for (int i = 0; i < defaultCount; i++) {
            sizes.push_back(rand() % 100 + 1);
        }
    } else {
        stringstream ss(input);
        string item;
        while (getline(ss, item, ',')) {
            if (item.length() > 0) {
                sizes.push_back(atoi(item.c_str()));
            }
        }
    }
    return sizes;
}

// Helper: compute per-PM loads from an assignment
vector<int> getPMLoads(const vector<int>& assignment, const vector<int>& vmSizes, int numPMs) {
    vector<int> loads(numPMs, 0);
    for (size_t i = 0; i < assignment.size(); i++) {
        loads[assignment[i]] += vmSizes[i];
    }
    return loads;
}

// Helper: read one number from the config text, or use the fallback if it is missing
double readNumber(const string& config, const string& key, double fallback) {
    size_t pos = config.find("\"" + key + "\"");
    if (pos == string::npos) return fallback;
    pos = config.find(":", pos);
    return pos == string::npos ? fallback : atof(config.substr(pos + 1).c_str());
}

// Helper: was this algorithm chosen in the dashboard? With no list, all of them run.
bool isChosen(const string& config, const string& id) {
    size_t start = config.find("\"algorithms\"");
    if (start == string::npos) return true;
    size_t end = config.find("]", start);
    size_t pos = config.find("\"" + id + "\"", start);
    return pos != string::npos && pos < end;
}

template<typename AlgoFunc>
void runAndRecord(ofstream& out, string name, string desc,
                  string complexity, string paper, string paperRef, string paperConcept,
                  AlgoFunc func,
                  VMPlacementProblem& problem,
                  const vector<int>& vmSizes, int numPMs,
                  bool isFirst, bool optimal) {

    clock_t start = clock();
    vector<int> assignment = func(problem);
    clock_t end = clock();

    int makespan = problem.calculateMakespan(assignment);
    long long timeMicro = (end - start) * 1000000 / CLOCKS_PER_SEC;
    vector<int> pmLoads = getPMLoads(assignment, vmSizes, numPMs);

    if (!isFirst) out << ",\n";
    out << "    {\n";
    out << "      \"name\": \"" << name << "\",\n";
    out << "      \"description\": \"" << desc << "\",\n";
    out << "      \"complexity\": \"" << complexity << "\",\n";
    out << "      \"paper\": \"" << paper << "\",\n";
    out << "      \"paperRef\": \"" << paperRef << "\",\n";
    out << "      \"paperConcept\": \"" << paperConcept << "\",\n";
    out << "      \"time_us\": " << timeMicro << ",\n";
    out << "      \"makespan\": " << makespan << ",\n";
    out << "      \"is_optimal\": " << (optimal ? "true" : "false") << ",\n";
    out << "      \"pm_loads\": [";
    for (int i = 0; i < numPMs; i++) {
        out << pmLoads[i];
        if (i < numPMs - 1) out << ", ";
    }
    out << "]\n";
    out << "    }";

    cout << "  " << name << " - Makespan: " << makespan
         << ", Time: " << timeMicro << " us" << endl;
}

int main() {
    cout << "\n========================================" << endl;
    cout << "      CLOUD OPTIMUS - VM PLACEMENT      " << endl;
    cout << "========================================\n" << endl;

    int num_vms = 15;
    int num_pms = 4;
    string vm_sizes_str = "";
    string configContent;

    ifstream configFile("config.json");
    if (configFile.is_open()) {
        string line;
        while (getline(configFile, line)) {
            configContent += line;
        }
        configFile.close();

        // Find num_vms
        size_t pos = configContent.find("\"num_vms\"");
        if (pos != string::npos) {
            pos = configContent.find(":", pos);
            string numStr = configContent.substr(pos + 1);
            num_vms = atoi(numStr.c_str());
        }

        // Find num_pms
        pos = configContent.find("\"num_pms\"");
        if (pos != string::npos) {
            pos = configContent.find(":", pos);
            string numStr = configContent.substr(pos + 1);
            num_pms = atoi(numStr.c_str());
        }

        // Find vm_sizes
        pos = configContent.find("\"vm_sizes\"");
        if (pos != string::npos) {
            pos = configContent.find("\"", pos + 10);
            size_t end = configContent.find("\"", pos + 1);
            if (end != string::npos) {
                vm_sizes_str = configContent.substr(pos + 1, end - pos - 1);
            }
        }
    }

    int gaPopulation = (int)readNumber(configContent, "ga_pop_size", 30);
    int gaGenerations = (int)readNumber(configContent, "ga_generations", 50);
    double gaMutationRate = readNumber(configContent, "ga_mutation_rate", 0.1);
    bool isFirst = true;

    vector<int> vmSizes = parseVMSizes(vm_sizes_str, num_vms);
    VMPlacementProblem problem(vmSizes, num_pms);

    cout << "Configuration:" << endl;
    cout << "  - Virtual Machines: " << (int)vmSizes.size() << endl;
    cout << "  - Physical Machines: " << num_pms << endl;
    cout << "  - VM Sizes: [";
    for (size_t i = 0; i < vmSizes.size() && i < 10; i++) {
        cout << vmSizes[i];
        if (i < vmSizes.size()-1 && i < 9) cout << ", ";
    }
    if (vmSizes.size() > 10) cout << ", ...";
    cout << "]\n" << endl;

    cout << "Running Algorithms..." << endl;
    cout << "========================================\n" << endl;

    ofstream out("results.json");
    out << "{\n";
    out << "  \"timestamp\": \"User Input Run\",\n";
    out << "  \"configuration\": {\n";
    out << "    \"num_vms\": " << (int)vmSizes.size() << ",\n";
    out << "    \"num_pms\": " << num_pms << ",\n";
    out << "    \"vm_sizes\": [";
    for (size_t i = 0; i < vmSizes.size(); i++) {
        out << vmSizes[i];
        if (i < vmSizes.size()-1) out << ", ";
    }
    out << "]\n";
    out << "  },\n";
    out << "  \"results\": [\n";

    if (isChosen(configContent, "graham")) {
        runAndRecord(out,
            "Graham List Scheduling",
            "Greedy LPT — assigns largest VMs first to the least loaded PM. Provably ≤ 4/3 optimal.",
            "O(n log n)",
            "beloglazov", "Beloglazov et al.",
            "Workload consolidation & active server reduction via greedy bin-packing.",
            [](VMPlacementProblem& p) { return GrahamListScheduling::schedule(p); },
            problem, vmSizes, num_pms, isFirst, false);
        isFirst = false;
    }

    if (isChosen(configContent, "galeshapley")) {
        runAndRecord(out,
            "Gale-Shapley Matching",
            "Stable bipartite matching — VMs and PMs express preferences; stable assignment emerges.",
            "O(n^2)",
            "ferdaus", "Ferdaus et al.",
            "Network-aware co-placement via preference-based stable matching.",
            [](VMPlacementProblem& p) { return GaleShapleyVMPlacement::schedule(p); },
            problem, vmSizes, num_pms, isFirst, false);
        isFirst = false;
    }

    if (isChosen(configContent, "kk")) {
        runAndRecord(out,
            "Karmarkar-Karp",
            "Number-partitioning differencing heuristic — repeatedly merges the two heaviest bins.",
            "O(n log n)",
            "usmani", "Usmani & Singh",
            "Intelligent VM migration and workload-driven consolidation to avoid overload.",
            [](VMPlacementProblem& p) { return KarmarkarKarp::schedule(p); },
            problem, vmSizes, num_pms, isFirst, false);
        isFirst = false;
    }

    if (isChosen(configContent, "genetic")) {
        runAndRecord(out,
            "Genetic Algorithm",
            "Evolutionary with crossover and mutation, elitism.",
            "O(g*n*p)",
            "koubaa", "Koubàa et al.",
            "Neighbourhood exploration akin to Tabu search; idle PM avoidance via fitness pressure.",
            [&](VMPlacementProblem& p) {
                GeneticAlgorithm ga(gaPopulation, gaMutationRate, gaGenerations);
                return ga.solve(p);
            },
            problem, vmSizes, num_pms, isFirst, false);
        isFirst = false;
    }

    if (isChosen(configContent, "bnb")) {
        cout << "  Branch & Bound (Optimal Solver) running..." << endl;
        runAndRecord(out,
            "Branch & Bound",
            "Exact optimal solver — exhaustive backtracking with aggressive pruning and symmetry breaking.",
            "O(n!)",
            "lopezpires", "Lopez Pires & Baran",
            "Multi-objective optimisation; provides the optimal anchor for efficiency metrics.",
            [](VMPlacementProblem& p) {
                BranchAndBound solver;
                return solver.solve(p);
            },
            problem, vmSizes, num_pms, isFirst, true);
        isFirst = false;
    }

    out << "\n";
    out << "  ]\n";
    out << "}\n";
    out.close();

    cout << "\n========================================" << endl;
    cout << "\n✅ Results saved to results.json" << endl;
    cout << "📊 Open dashboard.html in browser" << endl;
    cout << "\n========================================\n" << endl;

    return 0;
}