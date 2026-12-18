# Knapsack Problem

USTHB · Advanced Algorithms and Complexity · Software Engineering · Group 2 · 2026–2027

[Submitted report (13-page PDF)](report/Knapsack_Group_2_LaTeX.pdf) · [LaTeX source](report/latex/main.tex)

The project compares exhaustive search and dynamic programming for 0/1 knapsack, and three greedy orders for fractional knapsack.

## Team and source layout

| Contributor | Responsibility | Source folder |
| --- | --- | --- |
| Bahri Nourhane | Recursive and iterative DFS | `src/dfs/` |
| Mahfi Marwa | BFS, CSV reader and data structures | `src/bfs/`, `src/common/` |
| Bousoufa Biya Amina | Top-down and bottom-up DP | `src/dp/` |
| Amara Meriem | Three fractional greedy strategies | `src/greedy/` |

## Quick test

From the repository root, build the DFS demo with a C++17 compiler.

```sh
g++ -std=c++17 -O2 -Isrc/common src/dfs/main.cpp src/dfs/DFS.cpp src/common/csvReader.cpp -o dfs
./dfs experiments/study/sample
```

In Windows PowerShell, run `.\dfs.exe experiments/study/sample` after compilation. For KB000001, both methods should return profit 3310 with weight 2351.

## Results and supplementary experiments

- `results/dfs/` contains timing summaries, memory measurements and a compressed CSV of DFS runs. A node limit leaves optimality unverified.
- `experiments/study/` contains the separate 52-case comparison and sample inputs. Its BFS and DP implementations are for the supplementary comparison.
- `experiments/verify/` contains a later DP table-budget check, separate from the submitted report. The full course dataset is required to rerun it.
- Compile each executable independently. The experiment folders are self-contained and have their own entry points.
- Compile `report/latex/main.tex` twice with pdfLaTeX from its directory, keeping the figures folder beside it.
