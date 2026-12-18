# Knapsack Problem

USTHB · Advanced Algorithms and Complexity · Software Engineering · Group 2 · 2026/2027

[Submitted report](Knapsack_Group2_Color.pdf) · [LaTeX source](main.tex)

| Contributor | Implementation | Source |
| --- | --- | --- |
| Bahri Nourhane | Recursive and iterative depth-first search | src/dfs |
| Mahfi Marwa | Breadth-first search, CSV reader and data structures | src/bfs and src/common |
| Bousoufa Biya Amina | Memoization and tabulation | src/dp |
| Amara Meriem | Fractional knapsack, three orderings | greedy_meriem/src/greedy |

## Run the project

Use g++ with C++17 from the repository root. Extract the course archive here so that
`knapsack_dataset_students/knapsack_n0010/instances_n0010.csv` exists.
On Windows PowerShell use `.\dfs.exe` in place of `./dfs`, and similarly for other programs.
Build each executable separately. Use a clean working copy because running a driver can replace CSV files in the current directory.

### Quick test

```sh
g++ -std=c++17 -O2 -Isrc/common src/dfs/main.cpp src/dfs/DFS.cpp src/common/csvReader.cpp -o dfs
./dfs knapsack_dataset_students
```

For KB000001 both versions return profit 3310, weight 2351 and IDs 1, 3, 5, 8 and 10.
To run all 15 sizes with three repetitions, use the following command.

```sh
./dfs knapsack_dataset_students dfs_run.csv
```

From 30 items, each search stops at 65,536 feasible nodes. A NODE_LIMIT row is a feasible incumbent with no proof of optimality. The archived measurements include separate memory probes. The driver records buffer sizes, not the process peak or the recursive stack probe.

### Breadth-first search

```sh
g++ -std=c++17 -O2 -Isrc/common src/bfs/main.cpp src/bfs/BFS.cpp src/common/csvReader.cpp -o bfs
./bfs
python results/bfs/graphs.py
```

The full BFS run can take hours. It writes BFS_results.csv in the working directory.
BFS.h defaults to 10 seconds, 4,000,000 generated nodes and 2,000,000 queued states per case.
LIMIT_REACHED rows do not establish optimality. The solver enqueues exclusion first and records a better feasible profit when generating an inclusion. The separate comparison driver below enqueues inclusion first and checks leaves. Both produce the same optimum on completed inputs, though ties and interrupted searches can differ.

The plotting scripts require pandas and matplotlib. The BFS plot uses the archived matched table shipped alongside graphs.py. It shows medians for greedy_trap cases measured on different machines.

### Dynamic programming and comparison

```sh
g++ -std=c++17 -O2 -Isrc/common -Isrc/dfs experiments/verify/dp_check.cpp src/common/csvReader.cpp src/dfs/DFS.cpp -o dp_check
./dp_check > dp_run.csv
g++ -std=c++17 -O2 -fno-optimize-sibling-calls -Isrc/common -Isrc/dfs experiments/study/compare.cpp src/common/csvReader.cpp src/dfs/DFS.cpp -o compare
./compare knapsack_dataset_students > matched_run.csv
```

The study selects replicates 1 and 2 for all families at n=10 and 20 and only greedy_trap for the six larger sizes through 250. Expect 52 inputs and 260 result rows.
The two experiment drivers contain their own BFS and 64-bit DP implementations. The memory figures in section 8 refer to the study driver. The team implementations in src/dp use int tables, with an additional vector of packed flags for memoization.
The supplementary coverage check solved 4,342 inputs and skipped 10,658 before allocation. The largest completed size under this particular budget was 1,000 items.
The team solvers throw std::length_error("CELL_LIMIT") above 600,000 cells. Check (n+1LL)*(capacity+1LL) before calling them or catch this exception.

### Fractional knapsack

```sh
g++ -std=c++17 -O2 -Isrc/common greedy_meriem/src/greedy/main.cpp greedy_meriem/src/greedy/FractionalKnapsack.cpp src/common/csvReader.cpp -o greedy
./greedy knapsack_dataset_students 3
python greedy_meriem/results/greedy/plot_results.py
```

Allow at least 4 GB of free disk space. The solver writes greedy_results.csv (45,000 data rows) and greedy_selections.csv (one row per selected item) at the repository root. The plot script reads the newly generated results there and writes greedy_graphs/.
The original repository uploads of the two detailed Greedy CSVs were incomplete. Regenerate both with the commands above. Do not use those historical extracts to estimate whole-dataset means.

## Reproduction notes after submission

The submitted PDF and TeX remain unchanged. A post-submission rerun with the lowest-weight rule breaking equal weights by higher profit, then original ID, reproduces the 15 reported mean profits to the displayed precision. The previous ID-only tie rule gave 91.43% mean relative quality. With the updated rule the three mean qualities are 92.23%, 91.50% and 100%. The strategies tie on 3,013 instances. The rerun uses steady_clock and three repetitions. Its timings depend on the machine and are separate from the submitted measurements.
