#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
CoreScalar Nav SDK v1.5.1 — Official Python ctypes Wrapper (Zero External Source Required)
"""

from __future__ import annotations
import os
import sys
import ctypes
import platform
import numpy as np

CS_OK               =  0
CS_ERR_INVALID_ARG  = -1
CS_ERR_CAPACITY     = -2
CS_ERR_ALLOC        = -3
CS_ERR_EVAL_EXPIRED = -4
CS_ERR_EVAL_LIMIT   = -5
CS_ERR_EVAL_TICKS   = -6


class CsMediumParams(ctypes.Structure):
    _fields_ = [
        ("c0", ctypes.c_double),
        ("lam_bar", ctypes.c_double),
        ("d_lam", ctypes.c_double),
        ("px", ctypes.c_double), ("py", ctypes.c_double), ("pz", ctypes.c_double),
        ("wx", ctypes.c_double), ("wy", ctypes.c_double), ("wz", ctypes.c_double),
        ("cx", ctypes.c_double), ("cy", ctypes.c_double), ("cz", ctypes.c_double),
        ("swirl_decay2", ctypes.c_double),
        ("is_3d", ctypes.c_int32),
    ]


class CsObstacle(ctypes.Structure):
    _fields_ = [
        ("x", ctypes.c_double), ("y", ctypes.c_double), ("z", ctypes.c_double),
        ("r", ctypes.c_double),
    ]


class CsWallSegment(ctypes.Structure):
    _fields_ = [
        ("ax", ctypes.c_double), ("ay", ctypes.c_double), ("az", ctypes.c_double),
        ("bx", ctypes.c_double), ("by", ctypes.c_double), ("bz", ctypes.c_double),
        ("r", ctypes.c_double),
    ]


class CsVortex(ctypes.Structure):
    _fields_ = [
        ("x", ctypes.c_double), ("y", ctypes.c_double), ("z", ctypes.c_double),
        ("jx", ctypes.c_double), ("jy", ctypes.c_double), ("jz", ctypes.c_double),
        ("core2", ctypes.c_double),
    ]


class CsSwarmConfig(ctypes.Structure):
    _fields_ = [
        ("max_agents", ctypes.c_int32),
        ("max_obstacles", ctypes.c_int32),
        ("max_walls", ctypes.c_int32),
        ("max_vortices", ctypes.c_int32),
        ("is_3d", ctypes.c_int32),
        ("r_agent", ctypes.c_double),
        ("d_hat_obs", ctypes.c_double),
        ("d_hat_agent", ctypes.c_double),
        ("max_dt", ctypes.c_double),
        ("max_turn_rate_rad_s", ctypes.c_double),
        ("heading_smoothing", ctypes.c_double),
        ("enable_local_yield", ctypes.c_int32),
    ]


class CsStepStats(ctypes.Structure):
    _fields_ = [
        ("active_agents", ctypes.c_int32),
        ("reached_agents", ctypes.c_int32),
        ("yielding_agents", ctypes.c_int32),
        ("max_turn_deg", ctypes.c_double),
        ("mean_turn_deg", ctypes.c_double),
        ("min_obs_clearance_m", ctypes.c_double),
        ("min_mut_clearance_m", ctypes.c_double),
        ("step_time_ms", ctypes.c_double),
    ]


def _default_library_path() -> str:
    here = os.path.dirname(os.path.abspath(__file__))
    root = os.path.abspath(os.path.join(here, "..", ".."))
    sys_name = platform.system().lower()
    if sys_name == "windows":
        return os.path.join(root, "lib", "win64", "corescalar_nav.dll")
    if sys_name == "darwin":
        return os.path.join(root, "lib", "macos", "libcorescalar_nav.dylib")
    return os.path.join(root, "lib", "linux_x86_64", "libcorescalar_nav.so")


def load_library(lib_path: str | None = None) -> ctypes.CDLL:
    path = lib_path or _default_library_path()
    lib = ctypes.CDLL(path)
    lib.cs_nav_version_string.argtypes = []
    lib.cs_nav_version_string.restype = ctypes.c_char_p
    lib.cs_nav_build_info.argtypes = []
    lib.cs_nav_build_info.restype = ctypes.c_char_p
    lib.cs_swarm_default_config.argtypes = [ctypes.POINTER(CsSwarmConfig)]
    lib.cs_swarm_default_config.restype = None
    lib.cs_swarm_default_medium.argtypes = [ctypes.POINTER(CsMediumParams), ctypes.c_int32]
    lib.cs_swarm_default_medium.restype = None
    lib.cs_swarm_create.argtypes = [ctypes.POINTER(CsSwarmConfig), ctypes.POINTER(ctypes.c_void_p)]
    lib.cs_swarm_create.restype = ctypes.c_int32
    lib.cs_swarm_destroy.argtypes = [ctypes.c_void_p]
    lib.cs_swarm_destroy.restype = None
    lib.cs_swarm_reset.argtypes = [ctypes.c_void_p]
    lib.cs_swarm_reset.restype = ctypes.c_int32
    lib.cs_swarm_set_medium.argtypes = [ctypes.c_void_p, ctypes.POINTER(CsMediumParams)]
    lib.cs_swarm_set_medium.restype = ctypes.c_int32
    lib.cs_swarm_set_vortices.argtypes = [ctypes.c_void_p, ctypes.POINTER(CsVortex), ctypes.c_int32]
    lib.cs_swarm_set_vortices.restype = ctypes.c_int32
    lib.cs_swarm_set_obstacles.argtypes = [ctypes.c_void_p, ctypes.POINTER(CsObstacle), ctypes.c_int32]
    lib.cs_swarm_set_obstacles.restype = ctypes.c_int32
    lib.cs_swarm_set_walls.argtypes = [ctypes.c_void_p, ctypes.POINTER(CsWallSegment), ctypes.c_int32]
    lib.cs_swarm_set_walls.restype = ctypes.c_int32
    lib.cs_swarm_get_work_bytes.argtypes = [ctypes.c_void_p, ctypes.POINTER(ctypes.c_uint64)]
    lib.cs_swarm_get_work_bytes.restype = ctypes.c_int32
    lib.cs_swarm_step.argtypes = [
        ctypes.c_void_p, ctypes.c_int32,
        ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double),
        ctypes.c_double,
        ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double),
        ctypes.POINTER(ctypes.c_uint8), ctypes.POINTER(CsStepStats),
    ]
    lib.cs_swarm_step.restype = ctypes.c_int32
    return lib


class CoreScalarSwarm:
    """High-level RAII Python interface around the prebuilt CoreScalar C SDK."""

    def __init__(
        self,
        max_agents: int,
        is_3d: bool = False,
        r_agent: float = 0.70,
        d_hat_obs: float = 2.5,
        d_hat_agent: float = 2.5,
        max_obstacles: int = 64,
        max_walls: int = 64,
        max_vortices: int = 8,
        max_dt: float = 0.10,
        max_turn_rate_rad_s: float = 0.0,
        heading_smoothing: float = 0.0,
        enable_local_yield: bool = True,
        lib_path: str | None = None,
    ):
        self._lib = load_library(lib_path)
        self._handle = ctypes.c_void_p()

        cfg = CsSwarmConfig()
        self._lib.cs_swarm_default_config(ctypes.byref(cfg))
        cfg.max_agents = int(max_agents)
        cfg.max_obstacles = int(max_obstacles)
        cfg.max_walls = int(max_walls)
        cfg.max_vortices = int(max_vortices)
        cfg.is_3d = 1 if is_3d else 0
        cfg.r_agent = float(r_agent)
        cfg.d_hat_obs = float(d_hat_obs)
        cfg.d_hat_agent = float(d_hat_agent)
        cfg.max_dt = float(max_dt)
        cfg.max_turn_rate_rad_s = float(max_turn_rate_rad_s)
        cfg.heading_smoothing = float(heading_smoothing)
        cfg.enable_local_yield = 1 if enable_local_yield else 0

        rc = self._lib.cs_swarm_create(ctypes.byref(cfg), ctypes.byref(self._handle))
        if rc != CS_OK:
            raise RuntimeError(f"cs_swarm_create failed with status={rc}")

    @property
    def version(self) -> str:
        return self._lib.cs_nav_version_string().decode("ascii")

    @property
    def build_info(self) -> str:
        return self._lib.cs_nav_build_info().decode("ascii")

    @property
    def work_bytes(self) -> int:
        wb = ctypes.c_uint64(0)
        assert self._lib.cs_swarm_get_work_bytes(self._handle, ctypes.byref(wb)) == CS_OK
        return int(wb.value)

    def set_medium(self, med: CsMediumParams) -> None:
        rc = self._lib.cs_swarm_set_medium(self._handle, ctypes.byref(med))
        if rc != CS_OK:
            raise RuntimeError(f"cs_swarm_set_medium failed: {rc}")

    def set_obstacles(self, obstacles: list[tuple[float, float, float, float]]) -> None:
        arr = (CsObstacle * len(obstacles))(*[CsObstacle(*o) for o in obstacles]) if obstacles else None
        rc = self._lib.cs_swarm_set_obstacles(self._handle, arr, len(obstacles))
        if rc != CS_OK:
            raise RuntimeError(f"cs_swarm_set_obstacles failed: {rc}")

    def set_walls(self, walls: list[tuple[float, float, float, float, float, float, float]]) -> None:
        arr = (CsWallSegment * len(walls))(*[CsWallSegment(*w) for w in walls]) if walls else None
        rc = self._lib.cs_swarm_set_walls(self._handle, arr, len(walls))
        if rc != CS_OK:
            raise RuntimeError(f"cs_swarm_set_walls failed: {rc}")

    def set_vortices(self, vortices: list[tuple[float, float, float, float, float, float, float]]) -> None:
        arr = (CsVortex * len(vortices))(*[CsVortex(*v) for v in vortices]) if vortices else None
        rc = self._lib.cs_swarm_set_vortices(self._handle, arr, len(vortices))
        if rc != CS_OK:
            raise RuntimeError(f"cs_swarm_set_vortices failed: {rc}")

    def reset(self) -> None:
        rc = self._lib.cs_swarm_reset(self._handle)
        if rc != CS_OK:
            raise RuntimeError(f"cs_swarm_reset failed: {rc}")

    def step(
        self,
        positions: np.ndarray,
        goals: np.ndarray,
        dt: float,
        out_velocities: np.ndarray | None = None,
        out_next_positions: np.ndarray | None = None,
        out_reached: np.ndarray | None = None,
    ) -> CsStepStats:
        pos = np.ascontiguousarray(positions, dtype=np.float64)
        gl = np.ascontiguousarray(goals, dtype=np.float64)
        n = pos.shape[0]
        v_ptr = out_velocities.ctypes.data_as(ctypes.POINTER(ctypes.c_double)) if out_velocities is not None else None
        np_ptr = out_next_positions.ctypes.data_as(ctypes.POINTER(ctypes.c_double)) if out_next_positions is not None else None
        r_ptr = out_reached.ctypes.data_as(ctypes.POINTER(ctypes.c_uint8)) if out_reached is not None else None
        stats = CsStepStats()
        rc = self._lib.cs_swarm_step(
            self._handle, n,
            pos.ctypes.data_as(ctypes.POINTER(ctypes.c_double)),
            gl.ctypes.data_as(ctypes.POINTER(ctypes.c_double)),
            float(dt), v_ptr, np_ptr, r_ptr, ctypes.byref(stats),
        )
        if rc != CS_OK:
            raise RuntimeError(f"cs_swarm_step failed: {rc}")
        return stats

    def close(self) -> None:
        if getattr(self, "_handle", None):
            self._lib.cs_swarm_destroy(self._handle)
            self._handle = ctypes.c_void_p()

    def __enter__(self) -> "CoreScalarSwarm":
        return self

    def __exit__(self, *args) -> None:
        self.close()

    def __del__(self) -> None:
        self.close()
