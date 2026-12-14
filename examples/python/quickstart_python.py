#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
CoreScalar Nav SDK v1.5.1 — 10-Minute Python Quickstart
Run:
    python3 quickstart_python.py
"""

import math
import numpy as np
from corescalar_nav import CoreScalarSwarm, CsMediumParams


def main():
    n = 64
    dt = 0.05
    angles = np.linspace(0.0, 2.0 * math.pi, n, endpoint=False)
    pos = np.ascontiguousarray(np.stack([40.0 * np.cos(angles), 40.0 * np.sin(angles), np.zeros(n)], axis=1))
    goals = np.ascontiguousarray(-pos)
    vel = np.zeros_like(pos)
    reached = np.zeros(n, dtype=np.uint8)

    with CoreScalarSwarm(
        max_agents=n, is_3d=False, r_agent=1.0,
        d_hat_obs=3.0, d_hat_agent=3.5, max_dt=dt,
        max_turn_rate_rad_s=6.0, heading_smoothing=0.15,
    ) as swarm:
        print(f"Loaded : {swarm.build_info}")
        swarm.set_medium(CsMediumParams(20.0, 1.0, 0.25, 0.8, 0.6, 0.0, 0.0, 0.0, 0.03, 0.0, 0.0, 0.0, 4000.0, 0))
        swarm.set_vortices([(0.0, 0.0, 0.0, 0.0, 0.0, 4000.0, 300.0)])
        swarm.set_obstacles([(-16.0, 12.0, 0.0, 4.5), (16.0, -12.0, 0.0, 4.5)])

        min_obs, min_mut, total_ms, steps = 1e18, 1e18, 0.0, 0
        for s in range(500):
            st = swarm.step(pos, goals, dt, out_velocities=vel, out_next_positions=pos, out_reached=reached)
            steps = s + 1
            total_ms += st.step_time_ms
            min_obs = min(min_obs, st.min_obs_clearance_m)
            min_mut = min(min_mut, st.min_mut_clearance_m)
            if st.reached_agents == n:
                break

        ms_tick = total_ms / steps
        print(
            f"[Python Quickstart] 2D Ring-{n} + 2 Obstacles + Vortex | "
            f"reached={int(reached.sum())}/{n} in {steps} steps | "
            f"minObs=+{min_obs:.3f}m minMut=+{min_mut:.3f}m | "
            f"{ms_tick:.4f} ms/tick ({1000.0/ms_tick:.0f} Hz) | mem={swarm.work_bytes/1024:.1f} KB"
        )
        assert int(reached.sum()) == n and min_obs > 0.0 and min_mut > 0.0


if __name__ == "__main__":
    main()
