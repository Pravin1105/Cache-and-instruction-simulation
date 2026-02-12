import csv
import matplotlib.pyplot as plt
import os

# Ensure output directory exists
os.makedirs("/Users/pravin/simulator/docs/reports", exist_ok=True)

# Input CSV file
csv_file = "/Users/pravin/simulator/docs/reports/cache_hit_rate.csv"

# Output image file
output_image = "/Users/pravin/simulator/docs/reports/cache_hit_rate.jpg"

# Data storage
cache_sizes = []
direct_rates = []
set_assoc_rates = []
fully_assoc_rates = []

# Read CSV
try:
    with open(csv_file, "r") as file:
        reader = csv.DictReader(file)

        for row in reader:
            cache_sizes.append(int(row["CacheSizeKB"]))
            direct_rates.append(float(row["Direct"]))
            set_assoc_rates.append(float(row["SetAssociative"]))
            fully_assoc_rates.append(float(row["FullyAssociative"]))

except FileNotFoundError:
    print("Error: CSV file not found.")
    print("Run cache_simulator first.")
    exit()

# Plot graph
plt.figure(figsize=(10, 6))

plt.plot(cache_sizes,
         direct_rates,
         marker='o',
         linewidth=2,
         label="Direct Mapped")

plt.plot(cache_sizes,
         set_assoc_rates,
         marker='s',
         linewidth=2,
         label="4-Way Set Associative")

plt.plot(cache_sizes,
         fully_assoc_rates,
         marker='^',
         linewidth=2,
         label="Fully Associative")

# Labels and styling
plt.xlabel("Cache Size (KB)", fontsize=12)
plt.ylabel("Hit Rate (%)", fontsize=12)
plt.title("Cache Size vs Cache Hit Rate", fontsize=14)

plt.grid(True, linestyle='--', alpha=0.6)
plt.legend()

# Save graph
plt.savefig(output_image, dpi=300, bbox_inches='tight')

plt.close()

print(f"Graph successfully saved to: {output_image}")
