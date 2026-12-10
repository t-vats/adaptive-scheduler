import time
import statistics

latencies = []

end = time.monotonic() + 30

while time.monotonic() < end :
	start = time.monotonic()
	time.sleep(0.01)
	delay = (time.monotonic() - start) * 1000 - 10
	latencies.append(max(0, delay))
latencies.sort()

print("Completed tasks:", len(latencies))
print("Average latency (ms):", statistics.mean(latencies))
print("Median latency (ms):", statistics.median(latencies))
print("P95 latency (ms):", latencies[int(0.95 * (len(latencies) -1))])
print("P99 latency (ms):", latencies[int(0.99 * (len(latencies)-1))])
print("Maximum latency (ms):", max(latencies))
print("Delays above 100 ms:", sum(x > 100 for x in latencies))
