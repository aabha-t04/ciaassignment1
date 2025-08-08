#include <iostream>
#include <vector>
#include <cmath>
#include <chrono>
#include <fstream>
#include <string>
#include <iomanip> // for setprecision
#include <cstring> // for strncmp

using namespace std;
using namespace std::chrono;

// Function to get memory usage in KB from /proc/self/status
size_t getMemoryUsageKB() {
    ifstream status_file("/proc/self/status");
    string line;
    while (getline(status_file, line)) {
        if (line.compare(0, 7, "VmPeak:") == 0) {
            size_t memKB;
            sscanf(line.c_str(), "VmPeak: %lu kB", &memKB);
            return memKB;
        }
    }
    return 0;
}

// N-body simulation function
void nBodySimulation(int n) {
    vector<vector<double>> pos(n, vector<double>(3));
    vector<vector<double>> vel(n, vector<double>(3, 0.0));
    vector<vector<double>> acc(n, vector<double>(3));
    vector<double> mass(n, 1.0);

    // Initialize positions
    for (int i = 0; i < n; ++i) {
        pos[i][0] = i * 1.0;
        pos[i][1] = i * 1.0;
        pos[i][2] = i * 1.0;
    }

    double G = 6.67430e-11;
    double dt = 0.01;

    for (int step = 0; step < 10; ++step) {
        for (int i = 0; i < n; ++i) {
            acc[i] = {0.0, 0.0, 0.0};
            for (int j = 0; j < n; ++j) {
                if (i == j) continue;
                double dx = pos[j][0] - pos[i][0];
                double dy = pos[j][1] - pos[i][1];
                double dz = pos[j][2] - pos[i][2];
                double dist = sqrt(dx * dx + dy * dy + dz * dz + 1e-10);
                double force = G * mass[i] * mass[j] / (dist * dist + 1e-10);
                acc[i][0] += force * dx / dist;
                acc[i][1] += force * dy / dist;
                acc[i][2] += force * dz / dist;
            }
        }

        for (int i = 0; i < n; ++i) {
            vel[i][0] += acc[i][0] * dt;
            vel[i][1] += acc[i][1] * dt;
            vel[i][2] += acc[i][2] * dt;
            pos[i][0] += vel[i][0] * dt;
            pos[i][1] += vel[i][1] * dt;
            pos[i][2] += vel[i][2] * dt;
        }
    }
}

int main() {
    int n;
    cout << "Enter number of bodies: ";
    cin >> n;

    auto start = high_resolution_clock::now();
    nBodySimulation(n);
    auto end = high_resolution_clock::now();

    chrono::duration<double> elapsed = end - start;
    size_t memoryKB = getMemoryUsageKB();

    cout << fixed << setprecision(3);
    cout << "Time taken: " << elapsed.count() << " seconds" << endl;
    cout << "Memory used: " << memoryKB << " KB" << endl;

    return 0;
}
