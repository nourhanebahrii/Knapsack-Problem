import os
import pandas as pd
import matplotlib.pyplot as plt

INPUT_FILE = "greedy_results.csv"
OUTPUT_DIR = "greedy_graphs"

STRATEGY_ORDER = [
    "Highest Value First",
    "Lowest Weight First",
    "Highest Value-to-Weight Ratio First"
]

def main():
    if not os.path.exists(INPUT_FILE):
        raise FileNotFoundError(
            "greedy_results.csv not found. Compile and run the C++ program first."
        )

    data = pd.read_csv(INPUT_FILE)
    if data.empty:
        raise ValueError("The results CSV is empty. Check the dataset path.")

    if (len(data) != 45000 or data.duplicated(["instance_id","strategy"]).any()
            or set(data.strategy) != set(STRATEGY_ORDER)
            or data.instance_id.nunique() != 15000
            or len(data.groupby(["n","strategy"])) != 45
            or not data.groupby(["n","strategy"]).size().eq(1000).all()):
        raise ValueError("Incomplete export. Run the solver for all 15 sizes first.")
    os.makedirs(OUTPUT_DIR, exist_ok=True)

    # Average execution time for each input size and strategy.
    times = (
        data.groupby(["n", "strategy"], as_index=False)["avg_time_ms"]
        .mean()
    )
    time_pivot = times.pivot(
        index="n", columns="strategy", values="avg_time_ms"
    )

    ax = time_pivot.reindex(columns=STRATEGY_ORDER).plot(
        marker="o", figsize=(10, 6), linewidth=2
    )
    ax.set_title("Fractional Knapsack - Average Execution Time")
    ax.set_xlabel("Number of items (n)")
    ax.set_ylabel("Average execution time (milliseconds)")
    ax.legend(title="Greedy strategy")
    ax.grid(True, linestyle="--", alpha=0.5)
    plt.tight_layout()
    plt.savefig(os.path.join(OUTPUT_DIR, "execution_time_comparison.png"), dpi=300)
    plt.close()

    # Average total profit obtained by each strategy.
    profits = (
        data.groupby(["n", "strategy"], as_index=False)["total_profit"]
        .mean()
    )
    profit_pivot = profits.pivot(
        index="n", columns="strategy", values="total_profit"
    )

    ax = profit_pivot.reindex(columns=STRATEGY_ORDER).plot(
        marker="o", figsize=(10, 6), linewidth=2
    )
    ax.set_title("Fractional Knapsack - Average Solution Quality")
    ax.set_xlabel("Number of items (n)")
    ax.set_ylabel("Average total profit")
    ax.legend(title="Greedy strategy")
    ax.grid(True, linestyle="--", alpha=0.5)
    plt.tight_layout()
    plt.savefig(os.path.join(OUTPUT_DIR, "solution_quality_comparison.png"), dpi=300)
    plt.close()

    # Mean time per strategy across all instances.
    overall_time = (
        data.groupby("strategy", as_index=False)["avg_time_ms"].mean()
        .set_index("strategy")
        .reindex(STRATEGY_ORDER)
    )
    plt.figure(figsize=(9, 6))
    overall_time["avg_time_ms"].plot(kind="bar")
    plt.title("Overall Average Execution Time by Strategy")
    plt.xlabel("Greedy strategy")
    plt.ylabel("Average execution time (milliseconds)")
    plt.xticks(rotation=15, ha="right")
    plt.grid(axis="y", linestyle="--", alpha=0.5)
    plt.tight_layout()
    plt.savefig(os.path.join(OUTPUT_DIR, "overall_execution_time.png"), dpi=300)
    plt.close()

    # Summary table for the report.
    summary = (
        data.groupby("strategy")
        .agg(
            mean_execution_time_ms=("avg_time_ms", "mean"),
            mean_total_profit=("total_profit", "mean"),
            number_of_instances=("instance_id", "nunique")
        )
        .reindex(STRATEGY_ORDER)
    )
    summary.to_csv(os.path.join(OUTPUT_DIR, "greedy_summary.csv"))

    print("Graphs and summary saved in:", OUTPUT_DIR)
    print(summary)

if __name__ == "__main__":
    main()
