#ifndef CORESCALAR_NAV_H
#define CORESCALAR_NAV_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CS_NAV_VERSION_MAJOR 1
#define CS_NAV_VERSION_MINOR 5
#define CS_NAV_VERSION_PATCH 1

#if defined(_WIN32) || defined(__CYGWIN__)
  #ifdef CS_NAV_BUILD_DLL
    #define CS_NAV_API __declspec(dllexport)
  #elif defined(CS_NAV_USE_DLL)
    #define CS_NAV_API __declspec(dllimport)
  #else
    #define CS_NAV_API
  #endif
#else
  #if defined(__GNUC__) && __GNUC__ >= 4
    #define CS_NAV_API __attribute__((visibility("default")))
  #else
    #define CS_NAV_API
  #endif
#endif

/* =========================================================================
 * Status Codes
 * ========================================================================= */
typedef enum cs_status_t {
    CS_OK               =  0,
    CS_ERR_INVALID_ARG  = -1,
    CS_ERR_CAPACITY     = -2,
    CS_ERR_ALLOC        = -3,
    CS_ERR_EVAL_EXPIRED = -4, /**< Evaluation expiration date exceeded. */
    CS_ERR_EVAL_LIMIT   = -5, /**< Requested max_agents exceeds evaluation cap. */
    CS_ERR_EVAL_TICKS   = -6  /**< Cumulative cs_swarm_step() tick limit exceeded. */
} cs_status_t;

/* =========================================================================
 * Data Structures (Plain C ABI, IEEE-754 FP64, Natural 8-Byte Alignment)
 * ========================================================================= */

/** Directional medium and background flow parameters (2D or 3D). */
typedef struct cs_medium_params_t {
    double  c0;           /**< Nominal base speed [m/s] (> 0). */
    double  lam_bar;      /**< Mean isotropic speed factor (default 1.0). */
    double  d_lam;        /**< Directional anisotropy amplitude along axis p. */
    double  px, py, pz;   /**< Unit principal anisotropy axis. */
    double  wx, wy, wz;   /**< Background rotational flow vector. */
    double  cx, cy, cz;   /**< Flow domain center [m]. */
    double  swirl_decay2; /**< Radial envelope decay scale^2 [m^2]. */
    int32_t is_3d;        /**< 0 = 2D planar, 1 = 3D airspace. */
} cs_medium_params_t;

/** Circular (2D) or spherical (3D) static obstacle. */
typedef struct cs_obstacle_t {
    double x, y, z; /**< Center coordinates [m]. */
    double r;       /**< Effective radius [m] (> 0). */
} cs_obstacle_t;

/**
 * 2D wall segment or 3D capsule segment static obstacle.
 * Surface clearance is evaluated against (wall.r + cfg.r_agent).
 */
typedef struct cs_wall_segment_t {
    double ax, ay, az; /**< Segment start point [m]. */
    double bx, by, bz; /**< Segment end point [m]. */
    double r;          /**< Wall half-thickness / capsule radius [m] (>= 0). */
} cs_wall_segment_t;

/** Localized rotational flow zone. */
typedef struct cs_vortex_t {
    double x, y, z;    /**< Flow center [m]. */
    double jx, jy, jz; /**< Rotational intensity vector. */
    double core2;      /**< Core regularization scale^2 [m^2] (> 0). */
} cs_vortex_t;

/** Swarm solver creation configuration (fixed pre-allocation). */
typedef struct cs_swarm_config_t {
    int32_t max_agents;          /**< Maximum number of agents (>= 1). */
    int32_t max_obstacles;       /**< Maximum number of circular/spherical obstacles (>= 0). */
    int32_t max_walls;           /**< Maximum number of wall/capsule segments (>= 0). */
    int32_t max_vortices;        /**< Maximum number of localized flow zones (>= 0). */
    int32_t is_3d;               /**< 0 = 2D, 1 = 3D. */
    double  r_agent;             /**< Agent physical radius [m] (> 0). */
    double  d_hat_obs;           /**< Obstacle avoidance activation margin [m] (> 0). */
    double  d_hat_agent;         /**< Inter-agent avoidance activation margin [m] (> 0). */
    double  max_dt;              /**< Nominal upper bound on tick dt [s] (default 0.10). */
    double  max_turn_rate_rad_s; /**< Max heading turn rate [rad/s]; <= 0 disables clamping. */
    double  heading_smoothing;   /**< Exponential heading blend [0.0, 0.95]; 0.0 disables. */
    int32_t enable_local_yield;  /**< 1 = arrived agents yield to transiting agents, 0 = off. */
} cs_swarm_config_t;

/** Per-tick diagnostics returned optionally by cs_swarm_step(). */
typedef struct cs_step_stats_t {
    int32_t active_agents;       /**< Agents moving during this tick. */
    int32_t reached_agents;      /**< Agents at goal after this tick. */
    int32_t yielding_agents;     /**< Agents currently yielding near goal. */
    double  max_turn_deg;        /**< Max heading change among moving agents [deg]. */
    double  mean_turn_deg;       /**< Mean heading change among moving agents [deg]. */
    double  min_obs_clearance_m; /**< Min surface clearance to static obstacles & walls [m] (1e18 if none). */
    double  min_mut_clearance_m; /**< Min mutual surface clearance among pairs [m] (1e18 if N<2). */
    double  step_time_ms;        /**< Pure solver wall-clock time for this tick [ms]. */
} cs_step_stats_t;

/** Opaque handle to a stateful CoreScalar swarm solver instance. */
typedef struct cs_swarm_context* cs_swarm_handle_t;

/* =========================================================================
 * Public Tick-Based C SDK API (Zero Heap Allocation Inside cs_swarm_step)
 * ========================================================================= */

/** Returns human-readable SDK version string (e.g., "1.5.1"). */
CS_NAV_API const char* cs_nav_version_string(void);

/** Returns build edition & evaluation limit summary string. */
CS_NAV_API const char* cs_nav_build_info(void);

/** Populates safe default configuration parameters. */
CS_NAV_API void cs_swarm_default_config(cs_swarm_config_t* out_cfg);

/** Populates a default isotropic, zero-flow medium (c0 = 20 m/s). */
CS_NAV_API void cs_swarm_default_medium(cs_medium_params_t* out_med, int32_t is_3d);

/** Allocates and initializes a stateful swarm solver context (one-time pre-allocation). */
CS_NAV_API cs_status_t cs_swarm_create(
    const cs_swarm_config_t* cfg,
    cs_swarm_handle_t* out_handle
);

/** Releases all memory associated with the swarm handle (NULL-safe). */
CS_NAV_API void cs_swarm_destroy(cs_swarm_handle_t handle);

/** Resets per-agent runtime state for a new episode (zero heap allocations). */
CS_NAV_API cs_status_t cs_swarm_reset(cs_swarm_handle_t handle);

/** Updates directional medium and background flow parameters (zero heap allocations). */
CS_NAV_API cs_status_t cs_swarm_set_medium(
    cs_swarm_handle_t handle,
    const cs_medium_params_t* medium
);

/** Updates localized flow zones (count <= cfg.max_vortices; zero heap allocations). */
CS_NAV_API cs_status_t cs_swarm_set_vortices(
    cs_swarm_handle_t handle,
    const cs_vortex_t* vortices,
    int32_t count
);

/** Updates circular/spherical static obstacles (count <= cfg.max_obstacles; zero heap allocations). */
CS_NAV_API cs_status_t cs_swarm_set_obstacles(
    cs_swarm_handle_t handle,
    const cs_obstacle_t* obstacles,
    int32_t count
);

/** Updates 2D wall / 3D capsule segment static obstacles (count <= cfg.max_walls; zero heap allocations). */
CS_NAV_API cs_status_t cs_swarm_set_walls(
    cs_swarm_handle_t handle,
    const cs_wall_segment_t* walls,
    int32_t count
);

/** Returns total pre-allocated working buffer footprint of this handle in bytes. */
CS_NAV_API cs_status_t cs_swarm_get_work_bytes(
    cs_swarm_handle_t handle,
    uint64_t* out_bytes
);

/**
 * Executes ONE synchronized collision-free control tick over interval dt [s].
 *
 * Runtime Properties:
 *   - ZERO dynamic heap allocations (malloc/new) during execution.
 *   - Safe for in-place position updates (out_next_positions_xyz == positions_xyz).
 *   - Automatic wake-up when caller updates an arrived agent's goal externally.
 */
CS_NAV_API cs_status_t cs_swarm_step(
    cs_swarm_handle_t handle,
    int32_t n_agents,
    const double* positions_xyz,
    const double* goals_xyz,
    double dt,
    double* out_velocities_xyz,
    double* out_next_positions_xyz,
    uint8_t* out_reached,
    cs_step_stats_t* out_stats
);

#ifdef __cplusplus
}
#endif

#endif /* CORESCALAR_NAV_H */
