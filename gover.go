package main

import (
	"fmt"
	"math"
	"math/rand"
	"runtime"
	"time"
)

func main() {
	n := 400
	G := 6.67430e-11
	dt := 0.01
	steps := 100

	positions := make([][2]float64, n)
	velocities := make([][2]float64, n)
	masses := make([]float64, n)

	for i := 0; i < n; i++ {
		positions[i][0] = rand.Float64() * 100
		positions[i][1] = rand.Float64() * 100
		velocities[i][0] = rand.Float64()
		velocities[i][1] = rand.Float64()
		masses[i] = rand.Float64()*10 + 1
	}

	// Run GC and capture memory before simulation
	runtime.GC()
	var memStart runtime.MemStats
	runtime.ReadMemStats(&memStart)

	start := time.Now()

	for step := 0; step < steps; step++ {
		forces := make([][2]float64, n)
		for i := 0; i < n; i++ {
			for j := 0; j < n; j++ {
				if i != j {
					dx := positions[j][0] - positions[i][0]
					dy := positions[j][1] - positions[i][1]
					dist := math.Sqrt(dx*dx+dy*dy) + 1e-9
					force := G * masses[i] * masses[j] / (dist * dist)
					forces[i][0] += force * dx / dist
					forces[i][1] += force * dy / dist
				}
			}
		}
		for i := 0; i < n; i++ {
			velocities[i][0] += forces[i][0] / masses[i] * dt
			velocities[i][1] += forces[i][1] / masses[i] * dt
			positions[i][0] += velocities[i][0] * dt
			positions[i][1] += velocities[i][1] * dt
		}
	}

	elapsed := time.Since(start).Seconds()

	// Capture memory after simulation
	var memEnd runtime.MemStats
	runtime.ReadMemStats(&memEnd)

	memUsedKB := float64(memEnd.Alloc-memStart.Alloc) / 1024.0

	fmt.Printf("Time taken: %.6f seconds\n", elapsed)
	fmt.Printf("Memory used: %.2f KB\n", memUsedKB)
}
