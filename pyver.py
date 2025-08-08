import random
import time
import tracemalloc

def simulate(n):
    positions = [[random.random(), random.random()] for _ in range(n)]
    velocities = [[0, 0] for _ in range(n)]
    masses = [random.random() for _ in range(n)]

    for _ in range(100):  # Fixed 100 time steps
        for i in range(n):
            for j in range(n):
                if i != j:
                    dx = positions[j][0] - positions[i][0]
                    dy = positions[j][1] - positions[i][1]
                    dist = (dx**2 + dy**2)**0.5 + 1e-10
                    force = masses[j] / dist**2
                    velocities[i][0] += force * dx / dist
                    velocities[i][1] += force * dy / dist

        for i in range(n):
            positions[i][0] += velocities[i][0]
            positions[i][1] += velocities[i][1]

if __name__ == "__main__":
    import sys
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 100

    tracemalloc.start()
    start = time.time()
    simulate(n)
    end = time.time()
    current, peak = tracemalloc.get_traced_memory()
    tracemalloc.stop()

    print(f"Time: {end - start:.2f} seconds")
    print(f"Peak memory usage: {peak / 1024:.2f} KB")
