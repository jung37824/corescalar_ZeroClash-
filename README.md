# CoreScalar Swarm Navigation SDK (Module 2 — v1.5.1)

**[English](README.md) | [한국어 (Korean)](README_KR.md)**

**Zero-Penetration, Zero-Allocation Real-Time 2D/3D Multi-Agent Collision Avoidance & Flow-Field Navigation SDK**  
Developed by **CoreScalar Inc.** *(NVIDIA Inception Program Member)* | Patent Pending

> **Core Technology Overview:**  
> CoreScalar Swarm Navigation SDK replaces heavy iterative optimization and high-dimensional matrix/tensor operations with **CoreScalar's proprietary scalarization of tensor operations**. This enables deterministic, real-time multi-agent collision avoidance at hundreds to tens of thousands of Hertz on a single CPU thread with strictly zero per-tick dynamic memory allocation.

---

## Live Side-by-Side Comparison Demo (ORCA / RVO2 vs. CoreScalar SDK v1.5.1)

![CoreScalar vs ORCA Live Side-by-Side Demo](docs/media/corescalar_vs_orca_demo.gif)

*Real trajectories compiled with C++17 (`-O3 -fno-fast-math`). Red rings mark exact continuous swept-segment collisions detected outside the solver timer.*  
*Scene 1: 2D Ring-64 (3.50x faster, 0 vs. 919 collisions) · Scene 2: 2D Narrow Doorway N=40 (100% vs. 57.5% arrival, 3.80x faster) · Scene 3: 3D Sphere-128 (4.49x faster, 0 vs. 1,266 collisions).*

---

## Executive Benchmark Summary

![CoreScalar Executive Benchmark Scorecard](docs/charts/chart4_executive_scorecard.png)

### Key Verified Results (vs. Industry-Standard ORCA / RVO2 & RVO2-3D)

All benchmarks were executed on identical single-thread C++17 (`g++ -O3 -std=c++17 -fno-fast-math`), identical spatial indexing, and identical environment physics, audited independently via continuous swept-segment clearance checks across every timestep $[t, t+\Delta t]$ outside the solver timer.

| Metric | CoreScalar SDK v1.5.1 | Industry Standard (ORCA / RVO2) | Advantage |
| :--- | :---: | :---: | :---: |
| **Continuous 0-Penetration Audit Pass Rate** | **13 / 13 (100%)** | 2 / 13 (15.4%) | **Strict 0 collisions across all 13 scenarios** |
| **2D Swarm Full-Load Speed ($N=2,000$)** | **567 Hz** (`1.76 ms/tick`) | 117 Hz (`8.54 ms/tick`) | **4.84x faster** (0 vs 6,867 collisions) |
| **3D Airspace Full-Load Speed ($N=2,000$)** | **402 Hz** (`2.49 ms/tick`) | 144 Hz (`6.92 ms/tick`) | **2.78x faster** (0 vs 7 collisions) |
| **3D Antipodal Sphere ($N=128$, 3D Flow)** | **7,970 Hz** (`0.125 ms/tick`) | 1,776 Hz (`0.563 ms/tick`) | **4.49x faster** (0 vs 1,266 collisions) |
| **2D Narrow Doorway Swap ($N=40$, Walls)** | **100% Arrival / 0 Cols** | 57.5% Arrival / 51 Cols | **Deadlock-free** & **3.80x faster** |
| **Pre-Allocated Working RAM ($N=2,000$)** | **305 KB (2D) / 307 KB (3D)** | 367 KB (2D) / 369 KB (3D) | **17% ~ 71% smaller RAM footprint** |
| **Per-Tick Heap Allocation (`malloc`/`new`)** | **0 B / tick (Verified)** | — | **Hard real-time & embedded safe** |
| **Large-Map Scaling ($M=4,000$ obstacles/walls)** | **0.314 ms/tick (3,183 Hz)** | 19.24 ms/tick (linear scan) | **61.2x faster** at $N=500, M=4,000$ |
| **Stripped Binary Footprint (Linux x86_64)** | **~76 KB** (`libcorescalar_nav.so`) | — | **Pure C99 ABI, 13 public `cs_*` symbols** |

---

## Detailed Benchmark Results

### 1. Real-Time Throughput Scaling (2D & 3D, $N = 200 \to 2,000$)

![Real-Time Throughput Scaling](docs/charts/chart1_realtime_scaling_hz.png)

### 2. Continuous Swept-Segment Safety & Clearance Audit

![Continuous Safety Audit](docs/charts/chart2_safety_clearance.png)

### 3. Embedded Memory Footprint & Large-Map Scaling ($M = 100 \to 4,000$)

![Memory and Map Scaling](docs/charts/chart3_memory_and_map_scaling.png)

### 4. Complete 13-Scenario Comparison Table

Full machine-readable benchmark data is available in [`benchmarks/corescalar_vs_orca_benchmark.json`](benchmarks/corescalar_vs_orca_benchmark.json).

| Scenario | ORCA Reach / Collisions | CoreScalar Reach / Collisions | ORCA Min Clr | CoreScalar Min Clr | ORCA Full-Load Hz | CoreScalar Full-Load Hz | Speedup | RAM (CS vs ORCA) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **2D Ring-64 (Flow Field)** | 100.0% / 919 | **100.0% / 0** | -0.794 m | **+0.213 m** | 7,848 Hz | **27,431 Hz** | **3.50x** | **10.7 KB** vs 32.3 KB |
| **3D Sphere-128 (3D Flow)** | 100.0% / 1,266 | **100.0% / 0** | -1.181 m | **+0.442 m** | 1,776 Hz | **7,970 Hz** | **4.49x** | **20.2 KB** vs 43.2 KB |
| **2D Doorway N=40 (Walls)** | 57.5% / 51 | **100.0% / 0** | -0.458 m | **+0.085 m** | 10,604 Hz | **40,326 Hz** | **3.80x** | **8.8 KB** vs 30.0 KB |
| **2D Warehouse N=80 (Mixed)** | 100.0% / 382 | **100.0% / 0** | -0.231 m | **+0.106 m** | 6,133 Hz | **15,284 Hz** | **2.49x** | **17.4 KB** vs 39.4 KB |
| **3D Beams+Sph N=64 (Mixed)** | 100.0% / 4 | **100.0% / 0** | -0.010 m | **+0.130 m** | 4,459 Hz | **16,713 Hz** | **3.75x** | **12.6 KB** vs 34.3 KB |
| **2D Scale N=200 (Obs+Flow)** | 100.0% / 81 | **100.0% / 0** | -0.341 m | **+0.123 m** | 4,819 Hz | **6,075 Hz** | **1.26x** | **36.6 KB** vs 61.1 KB |
| **2D Scale N=500 (Obs+Flow)** | 100.0% / 564 | **100.0% / 0** | -0.581 m | **+0.069 m** | 805 Hz | **2,818 Hz** | **3.50x** | **80.0 KB** vs 110.7 KB |
| **2D Scale N=1,000 (Obs+Flow)** | 99.8% / 2,157 | **100.0% / 0** | -1.120 m | **+0.032 m** | 302 Hz | **1,209 Hz** | **4.00x** | **155.1 KB** vs 196.0 KB |
| **2D Scale N=2,000 (Obs+Flow)** | 99.9% / 6,867 | **100.0% / 0** | -0.989 m | **+0.031 m** | 117 Hz | **567 Hz** | **4.84x** | **305.3 KB** vs 366.7 KB |
| **3D Scale N=200 (Obs+Flow)** | 100.0% / 0 | **100.0% / 0** | +0.019 m | **+0.880 m** | 4,451 Hz | **5,083 Hz** | **1.14x** | **38.5 KB** vs 62.9 KB |
| **3D Scale N=500 (Obs+Flow)** | 100.0% / 0 | **100.0% / 0** | +0.014 m | **+0.564 m** | 1,268 Hz | **2,072 Hz** | **1.63x** | **81.9 KB** vs 112.5 KB |
| **3D Scale N=1,000 (Obs+Flow)** | 100.0% / 2 | **100.0% / 0** | -0.204 m | **+0.495 m** | 451 Hz | **910 Hz** | **2.02x** | **157.0 KB** vs 197.9 KB |
| **3D Scale N=2,000 (Obs+Flow)** | 100.0% / 7 | **100.0% / 0** | -0.822 m | **+0.417 m** | 144 Hz | **402 Hz** | **2.78x** | **307.2 KB** vs 368.5 KB |

---

## Target Applications & Integration Role

* **Track A — UAV Swarms, UTM/GCS, Defense M&S, Maritime & Aerospace Simulation:** Native 3D airspace deconfliction under directional wind/flow fields, lightweight embedded footprint (~76 KB binary, ~307 KB RAM for 2,000 agents), and deterministic zero-allocation execution.
* **Track B — Warehouse AMR / FMS, Digital Twins, Game & Crowd AI Middleware:** Drop-in local collision avoidance & deadlock-resolution layer that pairs directly with existing global path planners (A\*, NavMesh, mission schedulers) via simple tick-based velocity/position setpoints.

### Transparent Operational Scope & Trade-offs
* **Global vs. Local Role:** CoreScalar Module 2 is a **local collision-avoidance, deadlock-resolution, and flow-field navigation layer**. In complex non-convex indoor mazes, feed intermediate waypoints from your global planner as `goals_xyz`.
* **Safety vs. Path-Length Trade-off:** In open sparse environments where ORCA passes within 1–2 cm of neighbors, CoreScalar intentionally maintains wider safety margins (+0.03 m to +1.2 m) to guarantee strict 0-penetration, resulting in ~15–35% more total travel steps in sparse open space.
* **Optional Heading Smoothness:** Built-in `max_turn_rate_rad_s` and `heading_smoothing` options suppress heading jitter for physical UAVs/AMRs and game characters (e.g., reducing worst-case turn change from 179.96° to 11.46° at `dt=0.05 s` with 0 collisions).

---

## Clean Tick-Based C99 API (`include/corescalar_nav.h`)

The SDK integrates into any C, C++, Python, or C# (Unity / .NET) main loop via a single C99 header (`include/corescalar_nav.h`) and opaque handle:

```c
cs_swarm_config_t cfg;
cs_swarm_default_config(&cfg);
cfg.max_agents = 500;
cfg.is_3d = 1;                  /* 0 = 2D planar, 1 = 3D airspace */
cfg.r_agent = 0.80;
cfg.max_turn_rate_rad_s = 6.0;  /* Optional turn-rate limiting */

cs_swarm_handle_t handle = NULL;
cs_swarm_create(&cfg, &handle); /* One-time O(N + M) pre-allocation */

/* Configure environment (zero heap allocations) */
cs_swarm_set_medium(handle, &medium);
cs_swarm_set_obstacles(handle, obstacles, n_obs);
cs_swarm_set_walls(handle, walls, n_walls);

/* Per-frame control loop (0 B dynamic heap allocation per tick) */
cs_swarm_step(handle, n_agents, positions_xyz, goals_xyz, dt,
              out_velocities_xyz, out_next_positions_xyz, out_reached, &stats);

cs_swarm_destroy(handle);
```

See reference integration templates in [`examples/`](examples/):
* Pure C99: [`examples/c/quickstart_c99.c`](examples/c/quickstart_c99.c)
* C++17 + CMake: [`examples/cpp/quickstart_cpp.cpp`](examples/cpp/quickstart_cpp.cpp)
* Python (`ctypes`): [`examples/python/corescalar_nav.py`](examples/python/corescalar_nav.py)
* C# / Unity (`DllImport`): [`examples/csharp/CoreScalarNav.cs`](examples/csharp/CoreScalarNav.cs)

---

## Repository Contents

> **Notice:** This public repository contains documentation, benchmark datasets, charts, the public C99 API header, and integration examples **only**. Neither proprietary source code nor precompiled evaluation binaries are hosted publicly.

```text
corescalar-swarm-nav-sdk/
├── README.md                                  # English overview & benchmarks
├── README_KR.md                               # Korean overview & benchmarks
├── LICENSE                                    # Proprietary license notice
├── SECURITY_AND_EVALUATION.md                 # Encrypted evaluation binary policy
├── include/corescalar_nav.h                   # Public C99 ABI header
├── examples/                                  # C99, C++17, Python, C# (Unity) integration templates
├── benchmarks/
│   ├── corescalar_vs_orca_benchmark.json      # Machine-readable 13-scenario dataset
│   └── BENCHMARK_METHODOLOGY.md               # Test setup & audit protocol
└── docs/
    ├── charts/                                # 300 DPI benchmark charts
    ├── media/
    │   └── corescalar_vs_orca_demo.gif        # Live 3-scene side-by-side comparison GIF
    └── EVALUATION_REQUEST_TEMPLATE.md         # Corporate PoC request form
```

---

## Request an Evaluation SDK (On-Request Corporate PoC)

To protect pending patent IP prior to patent publication, **precompiled evaluation binaries (`libcorescalar_nav.so` / `corescalar_nav.dll`) are issued strictly upon corporate evaluation request**.

Each evaluation package is individually generated with:
* AES-256 encrypted delivery archive + SHA-256 checksum + quickstart guide
* Per-organization unique tracking serial & embedded evaluation limits (default: 30 days, up to 2,000 agents, 100,000 ticks)
* Stripped C99 binary (~76 KB, strictly 13 public `cs_*` symbols, zero source exposure)

**How to Request:**  
Fill out [`docs/EVALUATION_REQUEST_TEMPLATE.md`](docs/EVALUATION_REQUEST_TEMPLATE.md) and email **`contact@corescalar.com`** (or visit **[https://corescalar.com](https://corescalar.com)**).

---

*Copyright © 2026 CoreScalar Inc. (주식회사 코어스칼라). All rights reserved.*
