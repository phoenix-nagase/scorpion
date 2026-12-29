"""Compare the US programs with Stagecoach, reporting aggregate counts only."""
from collections import Counter
from itertools import combinations
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import twins


def main():
    order = ["game", "gamevs", "stop", "loader", "movie", "missel", "tittle", "main"]
    programs = {name: twins.Index(twins.Program(name, "usa")) for name in order}
    print("| Source | Target | Target functions | Strict | GP | Near | Unmatched | Ambiguous |")
    print("| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |")
    for source, target in combinations(order, 2):
        rows = twins.match(programs[source], programs[target], 0.90)
        counts = Counter(row[3] for row in rows)
        ambiguous = sum(row[6] for row in rows)
        print(f"| {source} | {target} | {len(rows)} | {counts['strict']} | "
              f"{counts['gp']} | {counts['near']} | {counts[None]} | {ambiguous} |")


if __name__ == "__main__":
    main()
