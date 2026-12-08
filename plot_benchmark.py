import csv
from pathlib import Path

import matplotlib.pyplot as plt


folder = Path(__file__).resolve().parent
csv_path = folder / "benchmark.csv"

with csv_path.open(encoding="utf-8", newline="") as file:
    rows = list(csv.DictReader(file))

counts = [int(row["count"]) for row in rows]
insertion = [float(row["insertion_ms"]) for row in rows]
merge = [float(row["merge_ms"]) for row in rows]

plt.plot(counts, insertion, "o-", label="вставками")
plt.plot(counts, merge, "o-", label="слиянием")
plt.title("время сортировки стека")
plt.xlabel("количество чисел")
plt.ylabel("время, мс")
plt.yscale("log")
plt.grid(alpha=0.3)
plt.legend()
plt.tight_layout()
plt.savefig(folder / "benchmark.png", dpi=150)
