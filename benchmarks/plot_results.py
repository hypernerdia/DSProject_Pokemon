from pathlib import Path
import pandas as pd
import matplotlib.pyplot as plt

BASE_DIR = Path(__file__).resolve().parent
df = pd.read_csv(BASE_DIR / "results.csv")

def graph(col, title, ylabel, name, mascots, log=False):
    # rank structures at the largest N, lowest value first
    order = df[df["N"] == df["N"].max()].sort_values(col)["Structure"]
    plt.figure(figsize=(9, 5))
    for struct, mascot in zip(order, mascots):
        group = df[df["Structure"] == struct]
        plt.plot(group["N"], group[col], marker="o", label=f"{mascot}: {struct}")
    if log:
        plt.yscale("log")
    plt.title(title)
    plt.xlabel("Dataset Size (N)")
    plt.ylabel(ylabel)
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.savefig(BASE_DIR / name, dpi=120)
    plt.close()

# Mascots go from LOWEST line to HIGHEST line
graph("Ops_ms", "Operations Time vs. Dataset Size", "Time (ms)", "ops_time_vs_n.png",
      ["Pikachu the Speedster", "Eevee the All-Rounder", "Slowpoke the Unhurried"])
graph("Memory_MB", "Memory Footprint vs. Dataset Size", "Memory (MB)", "memory_vs_n.png",
      ["Joltik the Tiny", "Pichu the Light Packer", "Snorlax the Space Hog"])
graph("Load_ms", "Load Time vs. Dataset Size", "Time (ms)", "load_time_vs_n.png",
      ["Ninjask the Quick", "Pidgey the Steady", "Torkoal the Slow Starter"])
graph("Ops_ms", "Operations Time (Log Scale)", "Time (ms, log)", "ops_time_log.png",
      ["Lugia the Balance Keeper", "Vulpix the Middle Child", "Shuckle the Slowest"], log=True)
print("Saved 4 graphs")
