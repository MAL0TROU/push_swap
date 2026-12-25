
import subprocess
import random
import time
import matplotlib.pyplot as plt
import csv

EXECUTABLE = "./push_swap"
ALGORITHMS = ["--simple", "--medium", "--complex"]

results = {algo: [] for algo in ALGORITHMS}

for n in range(0, 1001):
    print(f"Testing n = {n}")

    numbers = list(range(n))
    random.shuffle(numbers)

    for algo in ALGORITHMS:
        start = time.perf_counter()

        subprocess.run(
            [EXECUTABLE] + list(map(str, numbers)) + [algo],
            stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL,
            check=False
        )

        end = time.perf_counter()

        elapsed = end - start
        results[algo].append(elapsed)

# Save results
with open("results.csv", "w", newline="") as file:
    writer = csv.writer(file)
    writer.writerow(["n"] + ALGORITHMS)

    for i in range(1001):
        writer.writerow([
            i,
            results["--simple"][i],
            results["--medium"][i],
            results["--complex"][i]
        ])

# Plot results
plt.figure(figsize=(12, 7))

for algo in ALGORITHMS:
    plt.plot(
        range(1001),
        results[algo],
        label=algo
    )

plt.xlabel("Number of elements (n)")
plt.ylabel("Execution time (seconds)")
plt.title("Push_swap Algorithm Performance")
plt.legend()
plt.grid(True)

plt.savefig("performance.png", dpi=300)
plt.show()

