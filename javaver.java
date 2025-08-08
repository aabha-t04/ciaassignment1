public class javaver {
    public static void main(String[] args) {
        int n = 400; 
        double[][] positions = new double[n][2];
        double[][] velocities = new double[n][2];
        double[] masses = new double[n];
        double G = 6.67430e-11;
        double dt = 0.01;
        int steps = 100;

        for (int i = 0; i < n; i++) {
            positions[i][0] = Math.random() * 100;
            positions[i][1] = Math.random() * 100;
            velocities[i][0] = Math.random();
            velocities[i][1] = Math.random();
            masses[i] = Math.random() * 10 + 1;
        }

        Runtime runtime = Runtime.getRuntime();
        runtime.gc(); // Run garbage collector to get a clean memory baseline
        long startMem = runtime.totalMemory() - runtime.freeMemory();
        long startTime = System.nanoTime();

        for (int step = 0; step < steps; step++) {
            double[][] forces = new double[n][2];
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (i != j) {
                        double dx = positions[j][0] - positions[i][0];
                        double dy = positions[j][1] - positions[i][1];
                        double dist = Math.sqrt(dx * dx + dy * dy) + 1e-9;
                        double force = (G * masses[i] * masses[j]) / (dist * dist);
                        forces[i][0] += force * dx / dist;
                        forces[i][1] += force * dy / dist;
                    }
                }
            }
            for (int i = 0; i < n; i++) {
                velocities[i][0] += forces[i][0] / masses[i] * dt;
                velocities[i][1] += forces[i][1] / masses[i] * dt;
                positions[i][0] += velocities[i][0] * dt;
                positions[i][1] += velocities[i][1] * dt;
            }
        }

        long endTime = System.nanoTime();
        long endMem = runtime.totalMemory() - runtime.freeMemory();

        double elapsedTimeSec = (endTime - startTime) / 1_000_000_000.0;
        double memoryUsedKB = (endMem - startMem) / 1024.0;

        System.out.printf("Time taken: %.6f seconds\n", elapsedTimeSec);
        System.out.printf("Memory used: %.2f KB\n", memoryUsedKB);
    }
}
