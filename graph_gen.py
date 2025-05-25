import matplotlib
matplotlib.use('TkAgg')
import pandas as pd
import matplotlib.pyplot as plt
import os

timing_csv = "results/timing.csv"
columns = ['Algorithm', 'Dataset', 'ExecutionTimeSeconds', 'TotalProfit', 'NumPallets', 'TotalPallets']

df = pd.read_csv(timing_csv, header=None, names=columns)

df['ExecutionTimeSeconds'] = pd.to_numeric(df['ExecutionTimeSeconds'], errors='coerce')
df = df[df['ExecutionTimeSeconds'] > 0]

df['ScaledExecutionTime'] = df['ExecutionTimeSeconds']

graphs_dir = "results/graphs"
os.makedirs(graphs_dir, exist_ok=True)

algorithms = df['Algorithm'].unique()

for algo in algorithms:
    algo_data = df[df['Algorithm'] == algo]

    if algo_data.empty:
        continue

    algo_data = algo_data.sort_values(by='TotalPallets')

    plt.figure(figsize=(10, 6))
    plt.plot(algo_data['TotalPallets'], algo_data['ScaledExecutionTime'], marker='o', linestyle='-', color='skyblue')

    plt.title(f"Execution Time vs Number of Pallets - {algo}")
    plt.xlabel('Number of Pallets')
    plt.ylabel('Execution Time')
    plt.grid(True)
    plt.tight_layout()

    filename = f"{graphs_dir}/{algo}_exec_time.png"
    plt.savefig(filename)
    plt.close()
