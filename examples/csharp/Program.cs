// CoreScalar Nav SDK v1.5.1 — C# Console / Unity Integration Quickstart
// .NET 8 Run (Linux):
//   LD_LIBRARY_PATH=../../lib/linux_x86_64 dotnet run
// Unity Usage:
//   1. Copy CoreScalarNav.cs to Assets/Scripts/
//   2. Copy corescalar_nav.dll (Win64) or libcorescalar_nav.so (Linux) to Assets/Plugins/x86_64/
//   3. Call _swarm.Step(...) inside FixedUpdate() using pre-allocated double[] arrays (zero GC alloc).

using System;
using CoreScalar.Navigation;

public static class Program
{
    public static void Main()
    {
        Console.WriteLine($"SDK Version : {CoreScalarSwarm.Version}");
        Console.WriteLine($"Build Info  : {CoreScalarSwarm.BuildInfo}");

        const int n = 32;
        const double dt = 0.05;

        NativeMethods.cs_swarm_default_config(out CsSwarmConfig cfg);
        cfg.MaxAgents = n;
        cfg.MaxObstacles = 2;
        cfg.MaxWalls = 0;
        cfg.MaxVortices = 1;
        cfg.Is3D = 0;
        cfg.RAgent = 1.0;
        cfg.DHatObs = 3.0;
        cfg.DHatAgent = 3.5;
        cfg.MaxDt = dt;
        cfg.MaxTurnRateRadS = 6.0;
        cfg.HeadingSmoothing = 0.15;

        using var swarm = new CoreScalarSwarm(cfg);

        NativeMethods.cs_swarm_default_medium(out CsMediumParams med, 0);
        med.C0 = 20.0;
        swarm.SetMedium(med);
        swarm.SetObstacles(new[]
        {
            new CsObstacle { X = -12.0, Y =  8.0, Z = 0.0, R = 4.0 },
            new CsObstacle { X =  12.0, Y = -8.0, Z = 0.0, R = 4.0 },
        });

        var pos = new double[n * 3];
        var goals = new double[n * 3];
        var vel = new double[n * 3];
        var reached = new byte[n];

        for (int i = 0; i < n; i++)
        {
            double ang = 2.0 * Math.PI * i / n;
            pos[3 * i + 0] = 35.0 * Math.Cos(ang);
            pos[3 * i + 1] = 35.0 * Math.Sin(ang);
            goals[3 * i + 0] = -pos[3 * i + 0];
            goals[3 * i + 1] = -pos[3 * i + 1];
        }

        double minObs = 1e18, minMut = 1e18;
        int steps = 0;
        for (int s = 0; s < 500; s++)
        {
            // Zero-alloc tick update (in-place pos update + velocity output)
            var st = swarm.Step(n, pos, goals, dt, vel, pos, reached);
            steps = s + 1;
            if (st.MinObsClearanceM < minObs) minObs = st.MinObsClearanceM;
            if (st.MinMutClearanceM < minMut) minMut = st.MinMutClearanceM;
            if (st.ReachedAgents == n) break;
        }

        Console.WriteLine($"[C# Quickstart] 2D N={n} | steps={steps} | minObs=+{minObs:F3}m minMut=+{minMut:F3}m | mem={swarm.WorkBytes} B");
    }
}
