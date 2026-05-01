import argparse
import os
import re
import subprocess
import statistics
from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np


AVG_FRAME_TIME_RE = re.compile(r"Average Frame Time:\s*([0-9.]+)\s*ms")
AVG_FPS_RE = re.compile(r"Average FPS:\s*([0-9.]+)\s*fps")


def run_once(
    exe_path: Path,
    mode: str,
    particles: int,
    iterations: int,
    init: int,
    time_step: float,
    softening: float,
    env_path: str,
    max_fps: int,
) -> tuple[float, float]:
    env = os.environ.copy()
    env["PATH"] = env_path + os.pathsep + env.get("PATH", "")

    cmd = [
        str(exe_path),
        "-m", mode,
        "-n", str(particles),
        "-i", str(init),
        "-t", str(time_step),
        "-s", str(softening),
        "-b", str(iterations),
    ]
    if max_fps > 0:
        cmd.extend(["-fps", str(max_fps)])

    proc = subprocess.run(
        cmd,
        cwd=str(exe_path.parent),
        env=env,
        capture_output=True,
        text=True,
        check=False,
    )
    output = (proc.stdout or "") + "\n" + (proc.stderr or "")
    if proc.returncode != 0:
        raise RuntimeError(f"Run failed for mode={mode}, n={particles}\n{output}")

    frame_match = AVG_FRAME_TIME_RE.search(output)
    fps_match = AVG_FPS_RE.search(output)
    if not frame_match or not fps_match:
        raise RuntimeError(f"Could not parse performance stats for mode={mode}, n={particles}\n{output}")

    return float(frame_match.group(1)), float(fps_match.group(1))


def summarize_runs(values: list[float]) -> tuple[float, float]:
    mean = statistics.mean(values)
    stdev = statistics.stdev(values) if len(values) > 1 else 0.0
    return mean, stdev


def main() -> None:
    parser = argparse.ArgumentParser(description="Benchmark sequential vs parallel Barnes-Hut and generate graphs/matrix.")
    parser.add_argument("--exe", default="build/N-body.exe", help="Path to executable")
    parser.add_argument("--ucrt-bin", default=r"C:\msys64\ucrt64\bin", help="Path to MSYS2 UCRT64 bin")
    parser.add_argument(
        "--particles",
        default="500,1000,2000,4000,6000",
        help="Comma-separated particle counts",
    )
    parser.add_argument("--repeats", type=int, default=1, help="Runs per mode per particle count")
    parser.add_argument("--iterations", type=int, default=500, help="Simulation iterations for each run (same for all N)")
    parser.add_argument("--max-fps", type=int, default=30, help="Wall-clock FPS cap (0 = unlimited); passed as -fps")
    parser.add_argument("--init", type=int, default=2, help="Initialization type")
    parser.add_argument("--time-step", type=float, default=0.0035)
    parser.add_argument("--softening", type=float, default=40.0)
    parser.add_argument("--out-dir", default="benchmark_results", help="Output directory")
    parser.add_argument(
        "--csv-name",
        default="combined_performance_matrix.csv",
        help="CSV filename inside out-dir",
    )
    args = parser.parse_args()

    exe_path = Path(args.exe).resolve()
    out_dir = Path(args.out_dir).resolve()
    out_dir.mkdir(parents=True, exist_ok=True)

    particle_counts = [int(x.strip()) for x in args.particles.split(",") if x.strip()]
    modes = ["seq", "par"]

    frame_time_means: dict[str, list[float]] = {m: [] for m in modes}
    frame_time_stdevs: dict[str, list[float]] = {m: [] for m in modes}
    fps_means: dict[str, list[float]] = {m: [] for m in modes}

    print("\n=== Running Benchmarks ===")
    print(f"Iterations per run: {args.iterations} | FPS cap: {args.max_fps or 'off'}")
    for n in particle_counts:
        print(f"\nParticle count: {n}")
        for mode in modes:
            frame_times = []
            fps_values = []
            for r in range(args.repeats):
                ft, fps = run_once(
                    exe_path=exe_path,
                    mode=mode,
                    particles=n,
                    iterations=args.iterations,
                    init=args.init,
                    time_step=args.time_step,
                    softening=args.softening,
                    env_path=args.ucrt_bin,
                    max_fps=args.max_fps,
                )
                frame_times.append(ft)
                fps_values.append(fps)
                print(f"  {mode} run {r+1}/{args.repeats}: frame={ft:.4f} ms, fps={fps:.3f}")

            ft_mean, ft_stdev = summarize_runs(frame_times)
            fps_mean, _ = summarize_runs(fps_values)

            frame_time_means[mode].append(ft_mean)
            frame_time_stdevs[mode].append(ft_stdev)
            fps_means[mode].append(fps_mean)

    seq = np.array(frame_time_means["seq"])
    par = np.array(frame_time_means["par"])
    speedup = seq / par

    # Console matrix/table
    print("\n=== Performance Matrix (Average Frame Time in ms) ===")
    print(f"{'Particles':>10} | {'Sequential':>12} | {'Parallel':>10} | {'Speedup(seq/par)':>16}")
    print("-" * 60)
    for i, n in enumerate(particle_counts):
        print(f"{n:10d} | {seq[i]:12.4f} | {par[i]:10.4f} | {speedup[i]:16.3f}x")

    # Save CSV
    csv_path = out_dir / args.csv_name
    with csv_path.open("w", encoding="utf-8") as f:
        f.write(
            "particles,sequential_ms,parallel_ms,sequential_fps,parallel_fps,speedup_seq_over_par,"
            "benchmark_iterations,max_fps_cap,repeats_per_mode\n"
        )
        for i, n in enumerate(particle_counts):
            f.write(
                f"{n},{seq[i]:.6f},{par[i]:.6f},{fps_means['seq'][i]:.6f},{fps_means['par'][i]:.6f},"
                f"{speedup[i]:.6f},{args.iterations},{args.max_fps},{args.repeats}\n"
            )

    # Speedup chart (replaces frame-time comparison chart)
    plt.figure(figsize=(9, 5))
    plt.plot(particle_counts, speedup, marker="o", linewidth=2.0, color="tab:green", label="Speedup (seq/par)")
    plt.axhline(1.0, linestyle="--", color="gray", linewidth=1.2, label="Parity (1.0x)")
    plt.xlabel("Particle Count")
    plt.ylabel("Speedup (x)")
    plt.title("Parallel Speedup over Sequential")
    plt.grid(True, alpha=0.3)
    plt.legend()
    plt.tight_layout()
    line_chart_path = out_dir / "frame_time_speedup_fps_cap.png"
    plt.savefig(line_chart_path, dpi=140)
    plt.close()

    # Heatmap matrix
    matrix = np.vstack([seq, par, speedup])
    row_labels = ["Sequential ms", "Parallel ms", "Speedup x"]
    plt.figure(figsize=(10, 3.8))
    im = plt.imshow(matrix, cmap="viridis", aspect="auto")
    plt.colorbar(im, shrink=0.85)
    plt.xticks(np.arange(len(particle_counts)), [str(n) for n in particle_counts])
    plt.yticks(np.arange(len(row_labels)), row_labels)
    plt.xlabel("Particle Count")
    plt.title("Performance Matrix")
    for i in range(matrix.shape[0]):
        for j in range(matrix.shape[1]):
            txt = f"{matrix[i, j]:.3f}"
            plt.text(j, i, txt, ha="center", va="center", color="white", fontsize=9)
    plt.tight_layout()
    heatmap_path = out_dir / "performance_matrix_heatmap_fps_cap.png"
    plt.savefig(heatmap_path, dpi=140)
    plt.close()

    print("\n=== Output Files ===")
    print(f"- CSV matrix: {csv_path}")
    print(f"- Line graph: {line_chart_path}")
    print(f"- Heatmap matrix: {heatmap_path}")


if __name__ == "__main__":
    main()
