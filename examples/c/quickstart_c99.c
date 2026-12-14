/*
 * CoreScalar Nav SDK v1.5.1 — Pure C99 Quickstart Example
 * Compile (Linux):
 *   gcc -O2 -std=c99 -I../../include quickstart_c99.c \
 *       -L../../lib/linux_x86_64 -Wl,-rpath,'$ORIGIN/../../lib/linux_x86_64' \
 *       -lcorescalar_nav -lm -o quickstart_c99
 */
#include "corescalar_nav.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    printf("SDK Version : %s\n", cs_nav_version_string());
    printf("Build Info  : %s\n", cs_nav_build_info());

    const int32_t n = 16;
    const double dt = 0.05;

    cs_swarm_config_t cfg;
    cs_swarm_default_config(&cfg);
    cfg.max_agents = n;
    cfg.max_obstacles = 1;
    cfg.max_walls = 0;
    cfg.max_vortices = 0;
    cfg.is_3d = 0;
    cfg.r_agent = 0.8;
    cfg.d_hat_obs = 2.5;
    cfg.d_hat_agent = 3.0;
    cfg.max_dt = dt;

    cs_swarm_handle_t handle = NULL;
    if (cs_swarm_create(&cfg, &handle) != CS_OK) {
        fprintf(stderr, "cs_swarm_create failed\n");
        return 1;
    }

    cs_obstacle_t pillar = { 0.0, 0.0, 0.0, 4.0 };
    cs_swarm_set_obstacles(handle, &pillar, 1);

    double pos[16 * 3];
    double goal[16 * 3];
    double vel[16 * 3];
    uint8_t reached[16];
    const double pi = 3.14159265358979323846;

    for (int32_t i = 0; i < n; ++i) {
        double ang = 2.0 * pi * (double)i / (double)n;
        pos[3 * i + 0] = 25.0 * cos(ang);
        pos[3 * i + 1] = 25.0 * sin(ang);
        pos[3 * i + 2] = 0.0;
        goal[3 * i + 0] = -pos[3 * i + 0];
        goal[3 * i + 1] = -pos[3 * i + 1];
        goal[3 * i + 2] = 0.0;
        reached[i] = 0;
    }

    double min_obs = 1e18, min_mut = 1e18, sum_ms = 0.0;
    int32_t steps = 0;
    for (int32_t s = 0; s < 400; ++s) {
        cs_step_stats_t st;
        /* In-place update (out_next_positions_xyz == positions_xyz) is safe */
        cs_status_t rc = cs_swarm_step(handle, n, pos, goal, dt, vel, pos, reached, &st);
        if (rc != CS_OK) {
            fprintf(stderr, "cs_swarm_step failed: %d\n", (int)rc);
            cs_swarm_destroy(handle);
            return 1;
        }
        steps = s + 1;
        sum_ms += st.step_time_ms;
        if (st.min_obs_clearance_m < min_obs) min_obs = st.min_obs_clearance_m;
        if (st.min_mut_clearance_m < min_mut) min_mut = st.min_mut_clearance_m;
        if (st.reached_agents == n) break;
    }

    uint64_t mem_bytes = 0;
    cs_swarm_get_work_bytes(handle, &mem_bytes);
    cs_swarm_destroy(handle);

    printf("[C99 Quickstart] 2D N=%d + center pillar | reached=%d/%d in %d steps | "
           "minObs=+%.3fm minMut=+%.3fm | %.4f ms/tick | mem=%llu B\n",
           n, n, n, steps, min_obs, min_mut, sum_ms / (double)steps, (unsigned long long)mem_bytes);
    return (min_obs > 0.0 && min_mut > 0.0) ? 0 : 1;
}
