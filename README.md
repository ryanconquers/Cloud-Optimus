# Cloud Optimus

### A Multi-Algorithm Framework for Virtual Machine Placement and Data Centre Scheduling

**Featuring an experimental hybrid optimisation strategy developed as part of the project**, combining Graham's List Scheduling, Tabu Search, VM migration and consolidation, and multi-objective evaluation.

Cloud Optimus is a C++-based simulation framework for exploring the Virtual Machine (VM) placement problem in data centres. It implements and compares classical scheduling heuristics, matching-based allocation, evolutionary optimisation, and exact search to study how virtual machines can be distributed across physical machines.

The project combines algorithmic optimisation with a Python-based execution server and an interactive web dashboard, allowing users to configure workloads, execute scheduling algorithms, and compare their performance through visual metrics.

---

## Overview

Data centres host multiple virtual machines across a limited number of physical machines. Poor placement decisions can lead to workload imbalance, inefficient resource utilisation, and increased execution time.

Cloud Optimus models this as a scheduling and load-balancing problem:

- **Input:** A set of virtual machines with different resource requirements.
- **Infrastructure:** A configurable number of physical machines.
- **Objective:** Distribute virtual machines across physical machines while minimising the maximum accumulated load (makespan).
- **Evaluation:** Compare algorithmic solutions using makespan, execution time, and physical-machine load distribution.

The framework includes heuristic approaches for efficient allocation and a Branch and Bound implementation that provides an exact optimisation benchmark.

## Original Contribution: Hybrid Optimisation Strategy

Beyond implementing established scheduling algorithms, Cloud Optimus includes an experimental hybrid optimisation strategy developed as part of the project.

The approach explores combining multiple optimisation techniques to improve VM placement decisions:

1. **Initial Allocation:** Uses Graham's List Scheduling to generate an initial VM-to-PM assignment.
2. **Tabu Search:** Explores alternative assignments through neighbourhood search and tabu memory.
3. **Migration and Consolidation:** Experiments with redistributing workloads between physical machines to improve load distribution.
4. **Genetic Algorithm Comparison:** Evaluates an evolutionary optimisation candidate alongside the hybrid approach.
5. **Multi-objective Evaluation:** Examines candidate allocations using a weighted scoring approach involving makespan, energy consumption, load balance, and resource utilisation.

The experimental implementation is maintained separately in `Hybrid.cpp`. It represents an ongoing exploration of hybrid metaheuristics and research-inspired approaches to data-centre resource allocation.

**Note:** The hybrid implementation is currently separate from the five-algorithm execution pipeline in `main.cpp`. Integrating it into the primary runner and conducting systematic comparative benchmarks are planned improvements.

---

## Algorithms Implemented

The main execution pipeline evaluates five approaches:

| Algorithm | Approach | Purpose |
|---|---|---|
| Graham's List Scheduling | Greedy LPT scheduling | Assigns larger VMs first to the least-loaded physical machine. |
| Gale–Shapley Matching | Stable matching | Explores preference-based VM-to-PM allocation. |
| Karmarkar–Karp | Number partitioning heuristic | Uses workload balancing through greedy partitioning. |
| Genetic Algorithm | Evolutionary optimisation | Searches for improved assignments using selection, crossover, and mutation. |
| Branch and Bound | Exact optimisation | Explores feasible assignments with lower-bound pruning and symmetry reduction. |

### Additional Research Modules

The repository also contains separate implementations and experiments involving:

- **Tabu Search:** Local-search optimisation using neighbourhood exploration and tabu memory.
- **Hybrid Optimisation:** An experimental research-integrated approach combining greedy scheduling, Tabu Search, migration and consolidation, and Genetic Algorithm comparison.
- **Multi-objective evaluation:** Experimental scoring based on makespan, energy consumption, load balance, and resource utilisation.

These modules are separate from the five-algorithm execution pipeline in `main.cpp`.

---

## Interactive Dashboard

The web dashboard provides a visual interface for configuring workloads and examining algorithm performance.

### Dashboard Capabilities

- Configure the number of virtual machines.
- Configure the number of physical machines.
- Specify VM workload sizes or generate random workloads.
- Configure Genetic Algorithm parameters.
- Execute the scheduling pipeline through the Python backend.
- Compare makespan and execution time.
- Examine physical-machine load distributions.
- View algorithm descriptions and associated research concepts.

### Visual Analytics

The dashboard presents comparative visualisations of:

- Makespan comparison
- Algorithm execution time
- Scheduling efficiency relative to the exact solution
- Physical-machine load distribution

---

## System Architecture

Cloud Optimus uses a lightweight three-layer architecture.

```text
                  USER
                   |
                   v
        +----------------------+
        |    Web Dashboard    |
        |      HTML / JS      |
        +----------------------+
                   |
              HTTP Request
                   |
                   v
        +----------------------+
        |    Python Server    |
        |    server.py        |
        +----------------------+
                   |
          Configuration Input
              config.json
                   |
                   v
        +----------------------+
        |   C++ Optimisation  |
        |      Engine         |
        +----------------------+
                   |
        +----------+-----------+
        |          |           |
        v          v           v
      Greedy    Heuristic    Exact
     Scheduling  Search     Search
        |          |           |
        +----------+-----------+
                   |
                   v
             results.json
                   |
                   v
        +----------------------+
        | Performance Metrics |
        | & Dashboard Charts  |
        +----------------------+
```

### Technology Stack

| Component | Technology |
|---|---|
| Core algorithms | C++ |
| Backend server | Python |
| HTTP handling | Python `http.server` |
| Dashboard | HTML, CSS, JavaScript |
| Visualisation | Chart.js |
| Configuration | JSON |
| Compilation | GCC / G++ |

---

## Project Structure

```text
Cloud-Optimus/
│
├── main.cpp
├── Hybrid.cpp
│
├── VMPlacementProblem.hpp
├── VirtualMachine.hpp
├── PhysicalServer.hpp
├── Datacenter.hpp
│
├── GrahamListScheduling.hpp
├── GaleShapley.hpp
├── KarmarkarKarp.hpp
├── GeneticAlgorithm.hpp
├── BranchAndBound.hpp
├── TabuSearch.hpp
│
├── server.py
├── graph.py
│
├── config.json
├── results.json
│
├── dashboard.html
├── dashboard2.html
│
├── combined_comparison.png
├── load_distribution.png
├── makespan_comparison.png
├── radar_chart.png
└── runtime_comparison.png
```

---

## Getting Started

### Prerequisites

Ensure the following are installed:

- C++ compiler supporting C++11 or later
- Python 3
- A modern web browser

### 1. Clone the Repository

```bash
git clone https://github.com/ryanconquers/Cloud-Optimus.git

cd Cloud-Optimus
```

### 2. Compile the C++ Engine

```bash
g++ -std=c++17 -O2 -o simulator main.cpp
```

### 3. Start the Python Server

```bash
python3 server.py
```

### 4. Open the Dashboard

Navigate to:

```text
http://localhost:8080
```

The dashboard communicates with the Python server, which updates the configuration, executes the compiled C++ program, and returns the generated results.

### Run Without the Dashboard

The C++ engine can also be executed independently:

```bash
./simulator
```

The resulting performance data is written to `results.json`.

---

## Configuration

Workload parameters are managed through `config.json`.

Example:

```json
{
  "num_vms": 15,
  "num_pms": 4,
  "vm_sizes": "",
  "ga_pop_size": 30,
  "ga_generations": 50,
  "ga_mutation_rate": 0.1,
  "algorithms": [
    "graham",
    "galeshapley",
    "kk",
    "genetic",
    "bnb"
  ]
}
```

| Parameter | Description |
|---|---|
| `num_vms` | Number of virtual machines |
| `num_pms` | Number of physical machines |
| `vm_sizes` | Comma-separated VM workload sizes; an empty value generates random sizes |
| `ga_pop_size` | Configured Genetic Algorithm population size |
| `ga_generations` | Configured Genetic Algorithm generations |
| `ga_mutation_rate` | Configured mutation rate |
| `algorithms` | Algorithm selection metadata |

**Implementation note:** The current C++ runner executes all five algorithms in `main.cpp` and uses hardcoded Genetic Algorithm parameters. The dashboard sends the algorithm selection and GA configuration fields, but these are not yet dynamically applied by the C++ runner.

---

## Performance Metrics

Cloud Optimus records the following metrics for each algorithm:

| Metric | Description |
|---|---|
| Makespan | Maximum workload assigned to any physical machine |
| Execution Time | Algorithm execution time, measured in microseconds |
| PM Load | Total workload allocated to each physical machine |
| Relative Efficiency | Makespan comparison against the exact solution |

The makespan objective is:

\[
\text{Makespan} = \max_{j \in PM} \left(\sum_{i \in VM_j} s_i\right)
\]

Where:

- \(PM\) represents the set of physical machines.
- \(VM_j\) represents the virtual machines assigned to physical machine \(j\).
- \(s_i\) represents the workload size of virtual machine \(i\).

A lower makespan indicates a more balanced allocation under the project's scheduling objective.

Relative scheduling efficiency is calculated as:

\[
\text{Efficiency} =
\frac{\text{Optimal Makespan}}
{\text{Algorithm Makespan}}
\times 100
\]

The Branch and Bound solution acts as the exact benchmark for the main comparison pipeline.

---

## Research Direction

Cloud Optimus explores the intersection of:

- Combinatorial optimisation
- Approximation and scheduling algorithms
- Resource allocation
- Metaheuristic optimisation
- Load balancing
- Data-centre resource management
- Energy-aware scheduling concepts

The broader research direction is to investigate how different optimisation strategies behave under varying workload configurations and infrastructure constraints.

---

## Future Improvements

Potential extensions include:

- Integrating the hybrid optimiser into the primary execution pipeline.
- Making dashboard algorithm selection dynamically control execution.
- Applying configurable GA parameters directly to the C++ engine.
- Introducing heterogeneous physical-machine capacities.
- Developing more realistic energy and power-consumption models.
- Incorporating migration costs and operational constraints.
- Benchmarking across larger workloads and repeated random seeds.
- Extending the objective function to support multi-objective optimisation.

---

## Repository

**GitHub:** [ryanconquers/Cloud-Optimus](https://github.com/ryanconquers/Cloud-Optimus)

*Cloud Optimus — Exploring intelligent resource allocation through algorithmic optimisation.*
