import pandas as pd
import matplotlib.pyplot as plt

from pathlib import Path
import sys

# Use the matched table distributed with the repository.
source = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).with_name("BFS_DFS_matched_instances.csv")
data = pd.read_csv(source)
family = "family_x" if "family_x" in data else "family"
data = data.loc[data[family].eq("greedy_trap") & data["status"].eq("PROCESSED")].copy()
if data.duplicated(["n", "instance_id"]).any():
    raise ValueError("Duplicate matched instance")
if data.empty or (data["max_profit"] != data["optimal_profit"]).any():
    raise ValueError("No common instance, or different optimal profits.")

data["BFS"] = data["time_ms"]
data["DFS recursive"] = data["recursive_us"] / 1000   # us -> ms
data["DFS iterative"] = data["iterative_us"] / 1000   # us -> ms

names = ["BFS", "DFS recursive", "DFS iterative"]
median = data.groupby("n")[names].median()
count = data.groupby("n").size()
print(pd.concat([count.rename("instances"), median], axis=1).to_string())

x = range(len(median))
plt.figure(figsize=(10, 6.5))
for name, marker, line in zip(names, ["o", "s", "^"], ["--", "-", "-"]):
    plt.plot(x, median[name], marker=marker, linestyle=line, label=name)
plt.yscale("log")
plt.xticks(x, [f"{n}\n({c})" for n, c in count.items()])
plt.xlabel("Number of items n (number of instances)")
plt.ylabel("Median execution time (ms, log scale)")
plt.title("greedy_trap instances: BFS and DFS execution times")
plt.grid(True, which="both", linestyle="--", alpha=0.4)
plt.legend()
plt.figtext(0.5, 0.01, "BFS and DFS were run on different machines: "
            "do not compare their absolute times.", ha="center", fontsize=9)
plt.tight_layout(rect=(0, 0.04, 1, 1))
plt.savefig("greedy_trap_comparison.png", dpi=300)
