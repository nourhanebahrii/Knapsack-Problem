Additional DP coverage run
Extract the course dataset next to dp_check.cpp so knapsack_dataset_students contains the 15 size folders.
g++ -O2 -std=c++17 -fno-optimize-sibling-calls dp_check.cpp csvReader.cpp -o dp_check
./dp_check > new_results.csv
The 600,000 cell limit is checked before allocation. A skipped input has no time or solution. Completed rows give mean times in microseconds across three runs and a common solution verified for both methods. profit_check.csv matches DFS optimal_profit with the DP profit on the 2,649 shared completed IDs. This separate implementation follows the DP recurrence described in the report.
The study folder contains the independent 52-input comparison with its own README.
