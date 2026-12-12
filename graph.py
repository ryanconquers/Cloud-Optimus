import matplotlib.pyplot as plt
import numpy as np

# Data from your simulation
algorithms = ['Graham', 'Gale-Shapley', 'Karmarkar-Karp', 'Genetic', 'Branch & Bound']
makespan = [15, 16, 15, 14, 13]  # Replace with your actual results
runtime = [18, 125, 22, 32000, 150000]  # Replace with your actual runtime in microseconds

# Set style
plt.style.use('dark_background')
colors = ['#ff6b6b', '#4ecdc4', '#45b7d1', '#96ceb4', '#ffeaa7']

# Figure 1: Makespan Comparison Bar Chart
fig1, ax1 = plt.subplots(figsize=(10, 6))
bars = ax1.bar(algorithms, makespan, color=colors, edgecolor='white', linewidth=1.5)
ax1.set_ylabel('Makespan', fontsize=12, color='white')
ax1.set_title('VM Placement - Makespan Comparison\n(7 VMs, 3 PMs, VM Sizes: 9,8,7,6,5,5,4)', 
              fontsize=14, color='white', pad=20)
ax1.set_facecolor('#1a1a1a')
fig1.patch.set_facecolor('#0a0a0a')
ax1.tick_params(colors='white')
ax1.set_ylim(0, max(makespan) + 5)

# Add value labels on bars
for bar, val in zip(bars, makespan):
    ax1.text(bar.get_x() + bar.get_width()/2, bar.get_height() + 0.5, 
             str(val), ha='center', va='bottom', color='white', fontweight='bold')

# Highlight optimal
bars[-1].set_color('#00ff00')
bars[-1].set_edgecolor('white')
ax1.text(bars[-1].get_x() + bars[-1].get_width()/2, bars[-1].get_height() + 1, 
         'OPTIMAL', ha='center', va='bottom', color='#00ff00', fontweight='bold', fontsize=10)

plt.tight_layout()
plt.savefig('makespan_comparison.png', dpi=150, facecolor='#0a0a0a')
plt.show()

# Figure 2: Runtime Comparison (Log Scale)
fig2, ax2 = plt.subplots(figsize=(10, 6))
bars2 = ax2.bar(algorithms, runtime, color=colors, edgecolor='white', linewidth=1.5)
ax2.set_ylabel('Runtime (microseconds)', fontsize=12, color='white')
ax2.set_title('Algorithm Runtime Comparison (Log Scale)', fontsize=14, color='white', pad=20)
ax2.set_facecolor('#1a1a1a')
fig2.patch.set_facecolor('#0a0a0a')
ax2.tick_params(colors='white')
ax2.set_yscale('log')

for bar, val in zip(bars2, runtime):
    ax2.text(bar.get_x() + bar.get_width()/2, bar.get_height(), 
             f'{val:,}', ha='center', va='bottom', color='white', fontsize=9)

plt.tight_layout()
plt.savefig('runtime_comparison.png', dpi=150, facecolor='#0a0a0a')
plt.show()

# Figure 3: Individual Algorithm Load Distribution (Subplots)
fig3, axes = plt.subplots(2, 3, figsize=(15, 10))
axes = axes.flatten()

# PM Loads for each algorithm (Replace with your actual data)
pm_loads = {
    'Graham': [25, 20, 15],
    'Gale-Shapley': [22, 18, 20],
    'Karmarkar-Karp': [25, 20, 15],
    'Genetic': [24, 19, 17],
    'Branch & Bound': [21, 20, 19]
}

for idx, algo in enumerate(algorithms):
    ax = axes[idx]
    loads = pm_loads[algo]
    pms = [f'PM{i+1}' for i in range(len(loads))]
    bars = ax.bar(pms, loads, color=colors[idx], edgecolor='white', linewidth=1.5)
    ax.set_ylabel('Load', color='white')
    ax.set_title(f'{algo}', color='white', fontweight='bold')
    ax.set_facecolor('#1a1a1a')
    ax.tick_params(colors='white')
    ax.set_ylim(0, 30)
    
    for bar, val in zip(bars, loads):
        ax.text(bar.get_x() + bar.get_width()/2, bar.get_height() + 0.5, 
                str(val), ha='center', va='bottom', color='white')

# Hide unused subplot
axes[5].set_visible(False)

fig3.suptitle('PM Load Distribution by Algorithm\n(7 VMs, 3 PMs)', 
              fontsize=16, color='white', y=1.02)
fig3.patch.set_facecolor('#0a0a0a')
plt.tight_layout()
plt.savefig('load_distribution.png', dpi=150, facecolor='#0a0a0a')
plt.show()

# Figure 4: Combined Comparison (Makespan + Efficiency)
fig4, ax4 = plt.subplots(figsize=(12, 6))

x = np.arange(len(algorithms))
width = 0.35

# Normalize makespan to percentage (optimal = 100%)
optimal_makespan = min(makespan)
efficiency = [(optimal_makespan / m) * 100 for m in makespan]

bars1 = ax4.bar(x - width/2, makespan, width, label='Makespan', color='#4ecdc4', edgecolor='white')
bars2 = ax4.bar(x + width/2, efficiency, width, label='Efficiency (%)', color='#ffeaa7', edgecolor='white')

ax4.set_xlabel('Algorithms', color='white')
ax4.set_ylabel('Makespan / Efficiency (%)', color='white')
ax4.set_title('Makespan vs Efficiency Comparison', fontsize=14, color='white', pad=20)
ax4.set_xticks(x)
ax4.set_xticklabels(algorithms, rotation=15, ha='right')
ax4.set_facecolor('#1a1a1a')
fig4.patch.set_facecolor('#0a0a0a')
ax4.tick_params(colors='white')
ax4.legend(loc='upper right', facecolor='#1a1a1a', edgecolor='white', labelcolor='white')

for bar, val in zip(bars1, makespan):
    ax4.text(bar.get_x() + bar.get_width()/2, bar.get_height() + 0.5, 
             str(val), ha='center', va='bottom', color='white', fontsize=9)

for bar, val in zip(bars2, efficiency):
    ax4.text(bar.get_x() + bar.get_width()/2, bar.get_height() + 1, 
             f'{val:.1f}%', ha='center', va='bottom', color='white', fontsize=9)

plt.tight_layout()
plt.savefig('combined_comparison.png', dpi=150, facecolor='#0a0a0a')
plt.show()

# Figure 5: Spider/Radar Chart for Multi-Objective Comparison
fig5, ax5 = plt.subplots(figsize=(10, 8), subplot_kw=dict(projection='polar'))

# Normalize metrics (lower is better for makespan and runtime)
metrics = ['Makespan\n(Optimal=13)', 'Runtime\n(µs)', 'Load Balance', 'Scalability']
num_vars = len(metrics)

# Scores for each algorithm (0-100, higher is better)
scores = {
    'Graham': [85, 100, 70, 90],
    'Gale-Shapley': [80, 95, 65, 85],
    'Karmarkar-Karp': [85, 100, 70, 90],
    'Genetic': [92, 30, 85, 75],
    'Branch & Bound': [100, 5, 95, 50]
}

angles = np.linspace(0, 2 * np.pi, num_vars, endpoint=False).tolist()
angles += angles[:1]

for algo, color in zip(algorithms, colors):
    values = scores[algo]
    values += values[:1]
    ax5.plot(angles, values, 'o-', linewidth=2, label=algo, color=color)
    ax5.fill(angles, values, alpha=0.1, color=color)

ax5.set_xticks(angles[:-1])
ax5.set_xticklabels(metrics, color='white', size=10)
ax5.set_ylim(0, 100)
ax5.set_yticks([20, 40, 60, 80, 100])
ax5.set_yticklabels(['20', '40', '60', '80', '100'], color='white')
ax5.set_title('Algorithm Performance Radar Chart\n(Higher Score = Better)', 
              fontsize=14, color='white', pad=30)
ax5.legend(loc='upper right', bbox_to_anchor=(1.3, 1.0), facecolor='#1a1a1a', 
           edgecolor='white', labelcolor='white')
ax5.set_facecolor('#1a1a1a')
fig5.patch.set_facecolor('#0a0a0a')
ax5.grid(color='#444')

plt.tight_layout()
plt.savefig('radar_chart.png', dpi=150, facecolor='#0a0a0a')
plt.show()

print("\n✅ Graphs saved:")
print("  1. makespan_comparison.png")
print("  2. runtime_comparison.png")
print("  3. load_distribution.png")
print("  4. combined_comparison.png")
print("  5. radar_chart.png")