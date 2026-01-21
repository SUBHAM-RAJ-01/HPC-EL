import pandas as pd
import matplotlib.pyplot as plt

# Read CSV data
data = pd.read_csv('results.csv')

# Create bar chart comparison
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 6))

# Static mapping
ax1.bar(data['Process'], data['Static_Time'], color='#e74c3c', alpha=0.8)
ax1.set_xlabel('Process Rank', fontsize=12)
ax1.set_ylabel('Execution Time (seconds)', fontsize=12)
ax1.set_title('Static Mapping - Load Imbalance', fontsize=14, fontweight='bold')
ax1.grid(axis='y', alpha=0.3)

# Dynamic mapping
ax2.bar(data['Process'], data['Dynamic_Time'], color='#27ae60', alpha=0.8)
ax2.set_xlabel('Process Rank', fontsize=12)
ax2.set_ylabel('Execution Time (seconds)', fontsize=12)
ax2.set_title('Dynamic Mapping - Balanced Load', fontsize=14, fontweight='bold')
ax2.grid(axis='y', alpha=0.3)

plt.tight_layout()
plt.savefig('load_balance_comparison.png', dpi=300, bbox_inches='tight')
print("Plot saved as load_balance_comparison.png")
plt.show()
