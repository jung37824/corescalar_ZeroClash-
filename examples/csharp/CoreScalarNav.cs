// CoreScalar Nav SDK v1.5.1 — Official C# (.NET 6/8 & Unity) P/Invoke Binding
// Verified byte-for-byte against x86_64 C99 ABI:
//   CsMediumParams = 112 B | CsObstacle = 32 B | CsWallSegment = 56 B
//   CsVortex       =  56 B | CsSwarmConfig = 80 B | CsStepStats = 56 B

using System;
using System.Runtime.InteropServices;

namespace CoreScalar.Navigation
{
    public enum CsStatus : int
    {
        Ok = 0,
        ErrInvalidArg = -1,
        ErrCapacity = -2,
        ErrAlloc = -3,
        ErrEvalExpired = -4,
        ErrEvalLimit = -5,
        ErrEvalTicks = -6
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct CsMediumParams
    {
        public double C0;
        public double LamBar;
        public double DLam;
        public double Px, Py, Pz;
        public double Wx, Wy, Wz;
        public double Cx, Cy, Cz;
        public double SwirlDecay2;
        public int Is3D;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct CsObstacle
    {
        public double X, Y, Z, R;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct CsWallSegment
    {
        public double Ax, Ay, Az;
        public double Bx, By, Bz;
        public double R;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct CsVortex
    {
        public double X, Y, Z;
        public double Jx, Jy, Jz;
        public double Core2;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct CsSwarmConfig
    {
        public int MaxAgents;
        public int MaxObstacles;
        public int MaxWalls;
        public int MaxVortices;
        public int Is3D;
        public double RAgent;
        public double DHatObs;
        public double DHatAgent;
        public double MaxDt;
        public double MaxTurnRateRadS;
        public double HeadingSmoothing;
        public int EnableLocalYield;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct CsStepStats
    {
        public int ActiveAgents;
        public int ReachedAgents;
        public int YieldingAgents;
        public double MaxTurnDeg;
        public double MeanTurnDeg;
        public double MinObsClearanceM;
        public double MinMutClearanceM;
        public double StepTimeMs;
    }

    public static class NativeMethods
    {
        // On Windows resolves corescalar_nav.dll; on Linux libcorescalar_nav.so; on macOS libcorescalar_nav.dylib.
        // In Unity, place the platform library under Assets/Plugins/<Arch>/ with name "corescalar_nav".
        private const string LibName = "corescalar_nav";

        [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr cs_nav_version_string();

        [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr cs_nav_build_info();

        [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
        public static extern void cs_swarm_default_config(out CsSwarmConfig outCfg);

        [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
        public static extern void cs_swarm_default_medium(out CsMediumParams outMed, int is3D);

        [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
        public static extern CsStatus cs_swarm_create(ref CsSwarmConfig cfg, out IntPtr outHandle);

        [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
        public static extern void cs_swarm_destroy(IntPtr handle);

        [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
        public static extern CsStatus cs_swarm_reset(IntPtr handle);

        [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
        public static extern CsStatus cs_swarm_set_medium(IntPtr handle, ref CsMediumParams medium);

        [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
        public static extern CsStatus cs_swarm_set_vortices(IntPtr handle, [In] CsVortex[] vortices, int count);

        [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
        public static extern CsStatus cs_swarm_set_obstacles(IntPtr handle, [In] CsObstacle[] obstacles, int count);

        [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
        public static extern CsStatus cs_swarm_set_walls(IntPtr handle, [In] CsWallSegment[] walls, int count);

        [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
        public static extern CsStatus cs_swarm_get_work_bytes(IntPtr handle, out ulong outBytes);

        [DllImport(LibName, CallingConvention = CallingConvention.Cdecl)]
        public static extern CsStatus cs_swarm_step(
            IntPtr handle,
            int nAgents,
            [In] double[] positionsXyz,
            [In] double[] goalsXyz,
            double dt,
            [Out] double[]? outVelocitiesXyz,
            [Out] double[]? outNextPositionsXyz,
            [Out] byte[]? outReached,
            out CsStepStats outStats
        );
    }

    /// <summary>Safe IDisposable wrapper for .NET / Unity FixedUpdate() loops (zero per-tick native alloc).</summary>
    public sealed class CoreScalarSwarm : IDisposable
    {
        private IntPtr _handle;

        public static string Version => Marshal.PtrToStringAnsi(NativeMethods.cs_nav_version_string()) ?? "";
        public static string BuildInfo => Marshal.PtrToStringAnsi(NativeMethods.cs_nav_build_info()) ?? "";

        public CoreScalarSwarm(CsSwarmConfig cfg)
        {
            var status = NativeMethods.cs_swarm_create(ref cfg, out _handle);
            if (status != CsStatus.Ok)
                throw new InvalidOperationException($"cs_swarm_create failed: {status}");
        }

        public void SetMedium(CsMediumParams medium) => Check(NativeMethods.cs_swarm_set_medium(_handle, ref medium));
        public void SetObstacles(CsObstacle[] obs) => Check(NativeMethods.cs_swarm_set_obstacles(_handle, obs, obs.Length));
        public void SetWalls(CsWallSegment[] walls) => Check(NativeMethods.cs_swarm_set_walls(_handle, walls, walls.Length));
        public void SetVortices(CsVortex[] vorts) => Check(NativeMethods.cs_swarm_set_vortices(_handle, vorts, vorts.Length));
        public void Reset() => Check(NativeMethods.cs_swarm_reset(_handle));

        public ulong WorkBytes
        {
            get
            {
                Check(NativeMethods.cs_swarm_get_work_bytes(_handle, out ulong bytes));
                return bytes;
            }
        }

        public CsStepStats Step(
            int nAgents, double[] positionsXyz, double[] goalsXyz, double dt,
            double[]? outVelocitiesXyz, double[]? outNextPositionsXyz, byte[]? outReached)
        {
            Check(NativeMethods.cs_swarm_step(
                _handle, nAgents, positionsXyz, goalsXyz, dt,
                outVelocitiesXyz, outNextPositionsXyz, outReached, out CsStepStats stats));
            return stats;
        }

        private static void Check(CsStatus st)
        {
            if (st != CsStatus.Ok) throw new InvalidOperationException($"CoreScalar API error: {st}");
        }

        public void Dispose()
        {
            if (_handle != IntPtr.Zero)
            {
                NativeMethods.cs_swarm_destroy(_handle);
                _handle = IntPtr.Zero;
            }
            GC.SuppressFinalize(this);
        }

        ~CoreScalarSwarm() => Dispose();
    }
}
