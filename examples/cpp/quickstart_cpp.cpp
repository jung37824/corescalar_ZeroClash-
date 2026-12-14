/*
 * CoreScalar Nav SDK v1.5.1 — C++17 Quickstart Example
 * Demonstrates:
 *   1) 2D Narrow Doorway Bidirectional Swap (Wall Segments + Smooth Turn-Rate Limit)
 *   2) 3D Airspace Swarm under Anisotropic Wind + 3D Rotational Flow Field + Spherical Obstacles
 *   3) Evaluation Agent Limit Guard Verification
 */
#include "corescalar_nav.h"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>

static void run_2d_doorway_demo() {
    const int32_t n = 24;
    const double dt = 0.05;

    cs_swarm_config_t cfg;
    cs_swarm_default_config(&cfg);
    cfg.max_agents = n;
    cfg.max_obstacles = 0;
    cfg.max_walls = 4;
    cfg.max_vortices = 0;
    cfg.is_3d = 0;
    cfg.r_agent = 0.65;
    cfg.d_hat_obs = 2.2;
    cfg.d_hat_agent = 2.4;
    cfg.max_dt = dt;
    cfg.max_turn_rate_rad_s = 6.0; // Smooth heading transition
    cfg.heading_smoothing = 0.15;

    cs_swarm_handle_t h = nullptr;
    assert(cs_swarm_create(&cfg, &h) == CS_OK);

    cs_medium_params_t med;
    cs_swarm_default_medium(&med, 0);
    med.c0 = 15.0;
    assert(cs_swarm_set_medium(h, &med) == CS_OK);

    const std::vector<cs_wall_segment_t> walls = {
        {  0.0,  16.0, 0.0,   0.0,   4.2, 0.0, 0.35}, // Upper doorway jamb
        {  0.0,  -4.2, 0.0,   0.0, -16.0, 0.0, 0.35}, // Lower doorway jamb
        {-30.0,  16.0, 0.0,  30.0,  16.0, 0.0, 0.35}, // North wall
        {-30.0, -16.0, 0.0,  30.0, -16.0, 0.0, 0.35}, // South wall
    };
    assert(cs_swarm_set_walls(h, walls.data(), static_cast<int32_t>(walls.size())) == CS_OK);

    std::vector<double> pos(n * 3, 0.0), goal(n * 3, 0.0), vel(n * 3, 0.0);
    for (int32_t i = 0; i < 12; ++i) {
        int32_t col = i / 4, row = i % 4;
        double lx = -12.0 - col * 3.5;
        double ly = -6.0 + row * 4.0;
        pos[3*i+0] = lx;   pos[3*i+1] = ly;
        goal[3*i+0] = -lx; goal[3*i+1] = ly;
        int32_t j = 12 + i;
        pos[3*j+0] = -lx;  pos[3*j+1] = ly;
        goal[3*j+0] = lx;  goal[3*j+1] = ly;
    }

    double min_wall = 1e18, min_mut = 1e18, max_turn = 0.0, sum_ms = 0.0;
    int32_t steps = 0, rch = 0;
    for (int32_t s = 0; s < 600; ++s) {
        cs_step_stats_t st{};
        assert(cs_swarm_step(h, n, pos.data(), goal.data(), dt, vel.data(), pos.data(), nullptr, &st) == CS_OK);
        steps = s + 1;
        rch = st.reached_agents;
        sum_ms += st.step_time_ms;
        if (st.min_obs_clearance_m < min_wall) min_wall = st.min_obs_clearance_m;
        if (st.min_mut_clearance_m < min_mut)  min_mut  = st.min_mut_clearance_m;
        if (st.max_turn_deg > max_turn) max_turn = st.max_turn_deg;
        if (rch == n) break;
    }
    uint64_t mem = 0;
    cs_swarm_get_work_bytes(h, &mem);
    cs_swarm_destroy(h);

    std::printf("[C++ 2D Doorway] N=%d | reached=%d/%d in %d steps | minWall=+%.3fm minMut=+%.3fm | maxTurn=%.2f deg | %.4f ms/tick | mem=%llu B\n",
                n, rch, n, steps, min_wall, min_mut, max_turn, sum_ms / steps, (unsigned long long)mem);
    assert(rch == n && min_wall > 0.0 && min_mut > 0.0);
}

static void run_3d_airspace_demo() {
    const int32_t n = 64;
    const double dt = 0.05;

    cs_swarm_config_t cfg;
    cs_swarm_default_config(&cfg);
    cfg.max_agents = n;
    cfg.max_obstacles = 2;
    cfg.max_walls = 2;
    cfg.max_vortices = 1;
    cfg.is_3d = 1;
    cfg.r_agent = 1.0;
    cfg.d_hat_obs = 3.0;
    cfg.d_hat_agent = 3.5;
    cfg.max_dt = dt;

    cs_swarm_handle_t h = nullptr;
    assert(cs_swarm_create(&cfg, &h) == CS_OK);

    cs_medium_params_t med;
    cs_swarm_default_medium(&med, 1);
    med.c0 = 24.0;
    med.d_lam = 0.25;
    med.wz = 0.02;
    assert(cs_swarm_set_medium(h, &med) == CS_OK);

    const cs_vortex_t vt{0.0, 0.0, 0.0, 1200.0, -800.0, 4000.0, 400.0};
    assert(cs_swarm_set_vortices(h, &vt, 1) == CS_OK);

    const cs_obstacle_t obs[2] = {{0.0, 20.0, 8.0, 5.0}, {0.0, -20.0, -8.0, 5.0}};
    assert(cs_swarm_set_obstacles(h, obs, 2) == CS_OK);

    const cs_wall_segment_t beams[2] = {
        {-16.0, -16.0, -30.0, -16.0, -16.0, 30.0, 2.0},
        { 16.0,  16.0, -30.0,  16.0,  16.0, 30.0, 2.0},
    };
    assert(cs_swarm_set_walls(h, beams, 2) == CS_OK);

    std::vector<double> pos(n * 3), goal(n * 3);
    const double golden = 3.14159265358979323846 * (3.0 - std::sqrt(5.0));
    for (int32_t i = 0; i < n; ++i) {
        double y = 1.0 - (2.0 * i + 1.0) / static_cast<double>(n);
        double rxy = std::sqrt(std::max(0.0, 1.0 - y * y));
        double th = golden * i;
        pos[3*i+0] = 45.0 * std::cos(th) * rxy;
        pos[3*i+1] = 45.0 * y;
        pos[3*i+2] = 45.0 * std::sin(th) * rxy;
        goal[3*i+0] = -pos[3*i+0];
        goal[3*i+1] = -pos[3*i+1];
        goal[3*i+2] = -pos[3*i+2];
    }

    double min_obs = 1e18, min_mut = 1e18, sum_ms = 0.0;
    int32_t steps = 0, rch = 0;
    for (int32_t s = 0; s < 500; ++s) {
        cs_step_stats_t st{};
        assert(cs_swarm_step(h, n, pos.data(), goal.data(), dt, nullptr, pos.data(), nullptr, &st) == CS_OK);
        steps = s + 1;
        rch = st.reached_agents;
        sum_ms += st.step_time_ms;
        if (st.min_obs_clearance_m < min_obs) min_obs = st.min_obs_clearance_m;
        if (st.min_mut_clearance_m < min_mut) min_mut = st.min_mut_clearance_m;
        if (rch == n) break;
    }
    uint64_t mem = 0;
    cs_swarm_get_work_bytes(h, &mem);
    cs_swarm_destroy(h);

    std::printf("[C++ 3D Airspace] N=%d | reached=%d/%d in %d steps | minStat=+%.3fm minMut=+%.3fm | %.4f ms/tick | mem=%llu B\n",
                n, rch, n, steps, min_obs, min_mut, sum_ms / steps, (unsigned long long)mem);
    assert(rch == n && min_obs > 0.0 && min_mut > 0.0);
}

int main() {
    std::printf("SDK Version : %s\n", cs_nav_version_string());
    std::printf("Build Info  : %s\n", cs_nav_build_info());

    run_2d_doorway_demo();
    run_3d_airspace_demo();

    // Verify evaluation cap triggers cleanly when requesting > max_agents
    cs_swarm_config_t big_cfg;
    cs_swarm_default_config(&big_cfg);
    big_cfg.max_agents = 50000;
    cs_swarm_handle_t big_h = nullptr;
    cs_status_t cap_rc = cs_swarm_create(&big_cfg, &big_h);
    std::printf("[Eval Cap Check] max_agents=50000 -> status=%d (expected CS_ERR_EVAL_LIMIT=-5 on Eval build)\n",
                static_cast<int>(cap_rc));
    if (big_h) cs_swarm_destroy(big_h);
    return 0;
}
