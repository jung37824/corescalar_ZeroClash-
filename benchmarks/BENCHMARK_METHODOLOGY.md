# Benchmark Methodology & Fairness Protocol

This document details the test environment, measurement protocol, and fairness controls used to generate [`corescalar_vs_orca_benchmark.json`](corescalar_vs_orca_benchmark.json).

## 1. Execution Environment
* **Compiler & Flags:** `g++ 12.2.0` (`-O3 -std=c++17 -shared -fPIC -fno-fast-math`, strict IEEE-754 FP64)
* **Execution Model:** Single-thread CPU execution (no GPU offloading, no multi-thread masking)
* **Platform:** Linux x86_64 (8 vCPU container)

## 2. Apples-to-Apples Fairness Controls
* **Identical Baseline Infrastructure:** Both CoreScalar SDK v1.5.1 and the industry-standard ORCA (RVO2 2D / RVO2-3D) baseline use identical spatial neighbor search and static obstacle indexing structures, isolating pure solver algorithmic performance.
* **Identical Kinematics & Timestep:** Both solvers operate under identical agent radii, directional speed limits, background flow fields, and physical timestep `dt` (`0.05 s` or `0.06 s`).
* **Full-Load Timing Metric (`FullLoad/Tick`):** To prevent late-stage speed skew (when most agents have already arrived and only a few remain moving), headline control rates (Hz) and speedups report the mean wall-clock execution time across the **first 50 all-active crossing ticks**. Both Full-Load and full-episode average timings are recorded in the JSON report.
* **Independent Continuous Collision Audit:** After every tick, an independent continuous swept-segment auditor checks exact minimum surface clearance over the continuous interval $\tau \in [0, 1]$ between all agent pairs and static obstacles/walls. All audit calculations run strictly **outside** the solver timer.

## 3. Known Architectural Trade-offs
* **Global Planning Scope:** CoreScalar Module 2 is a local collision-avoidance and flow-field navigation solver. For multi-room non-convex mazes, it is designed to receive intermediate waypoints from an existing global planner (A\*, NavMesh, or fleet scheduler).
* **Clearance vs. Step Count:** In sparse open environments, ORCA allows agents to graze within 1–2 cm (`+0.014 m ~ +0.019 m`), yielding shorter direct paths. CoreScalar prioritizes strict zero-penetration with wider margins (`+0.031 m ~ +0.880 m`), which can increase total travel steps by ~15–35% in sparse open space.
