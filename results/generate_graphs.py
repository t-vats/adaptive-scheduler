import matplotlib 
matplotlib.use("Agg")

import matplotlib.pyplot as plt
from pathlib import Path
from statistics import mean
import re

schedulers = ["linux", "fifo", "adaptive"]
labels = ["Default Linux", "Fixed FIFO", "Adaptive FIFO"]

Path("graphs").mkdir(exist_ok=True)

def extract(scheduler, test, pattern):
	values = []
	for i in range(1,4):
		file = Path(f"{scheduler}_{test}_{i}.txt")
		match = re.search(pattern, file.read_text())

		if not match:
			raise ValueError(f"Missing metric: {file}")
		values.append(float(match.group(1)))
	return values

def graph(test, pattern, title, ylabel, filename):
	trials = [extract(s, test, pattern) for s in schedulers]
	values = [mean(v) for v in trials]

	plt.figure(figsize=(7,4))
	bars = plt.bar(labels, values)

	for bar, value in zip(bars, values):
		plt.text(bar.get_x() + bar.get_width() / 2, value, f"{value:.2f}", ha="center", va="bottom")
	plt.title(title)
	plt.ylabel(ylabel)
	plt.ylim(0, max(values) * 1.20 if max(values) else 1)
	plt.tight_layout()
	plt.savefig(f"graphs/{filename}.png", dpi=300)
	plt.savefig(f"graphs/{filename}.pdf")
	plt.close()

	print(f"Generated: {filename}")

graph("cpu", r"events per second:\s*([\d.]+)", "CPU Throughput", "Events per second", "cpu_throughput")
graph("cpu", r"max:\s*([\d.]+)", "CPU Maximum Latency", "Latency (ms)", "cpu_max_latency")
graph("cpu", r"events \(avg/stddev\):\s*[\d.]+/([\d.]+)", "Thread Fairness", "Thread events standard deviation", "thread_fairness")
graph("starvation", r"Average latency \(ms\):\s*([\d.]+)","Hostile Workload Average Latency", "Latency (ms)", "hostile_avg_latency")
graph("starvation", r"P99 latency \(ms\):\s*([\d.]+)", "Hostile Workload P99 Latency", "Latency (ms)", "hostile_p99_latency")
graph("starvation", r"Maximum latency \(ms\):\s*([\d.]+)", "Hostile Workload Maximum Latency", "Latency (ms)", "hostile_max_latency")
graph("starvation", r"Completed tasks:\s*([\d.]+)", "Hostile Workload Completed Tasks", "Tasks", "hostile_completed_tasks")

print("All graphs generated successfully!")
