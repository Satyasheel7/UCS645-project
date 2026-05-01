## Barnes-Hut CPU Breakdown (Current Project)

This document describes the **current** implementation in this repository:
- `-m seq` -> sequential Barnes-Hut CPU
- `-m par` -> OpenMP parallel Barnes-Hut CPU

There is no GPU compute-shader Barnes-Hut path in the current code.

## High-Level Flow Per Simulation Step

1. Build/reset octree root bounding box
2. Insert particles into the octree
3. Compute node mass + center of mass bottom-up
4. Prune empty branches and compact child/sibling links
5. Compute gravitational force for each particle using Barnes-Hut traversal
6. Integrate particle positions and velocities

---

## 1) Bounding Box Reset

**Where:** `Octree::reset`, `ParallelOctreeCPU::reset`

- Finds global min/max XYZ of all particles.
- Sets root node bounds to those min/max values.
- Clears node/parent counters for this frame.

### Parallelism
- `seq`: single-thread loop.
- `par`: OpenMP reduction (`min`/`max`) over particles.

---

## 2) Tree Construction / Particle Insertion

### Sequential mode (`-m seq`)
**Where:** `ParticleSolverBHutCPUSeq::updateParticlePositions`

- For each particle, insert into one octree:
  - If node is empty leaf -> place particle there.
  - If node is occupied leaf -> subdivide and reinsert both particles deeper.
  - If node is internal -> descend to child based on octant.

### Parallel mode (`-m par`)
**Where:** `ParallelOctreeCPU::insert`

- Pre-expands upper tree levels to create task regions.
- Assigns particles to subtrees/tasks.
- Each task inserts into its own subtree memory region.
- Uses fine-grained locking during task assignment stage.

### Parallelism
- `seq`: full insertion loop is single-threaded.
- `par`: particle assignment and per-subtree insertion are OpenMP parallelized.

---

## 3) Mass/Center-of-Mass Propagation

**Where:** `Octree::propagate`, `ParallelOctreeCPU::propagate`

- Bottom-up aggregation over parent nodes.
- For each parent:
  - Sum child masses.
  - Compute weighted center of mass.

### Parallelism
- `seq`: single-thread bottom-up loop.
- `par`: subtree-level propagation and part of upper-level propagation run in parallel.

---

## 4) Pruning and Sibling Relinking

**Where:** `Octree::prune`, `ParallelOctreeCPU::prune`

- Removes empty branches from traversal path.
- Rebuilds child sibling chain (`next`) to skip empty nodes.
- Keeps traversal compact and faster.

### Parallelism
- `seq`: single-thread parent scan.
- `par`: subtree prune stage is OpenMP parallelized.

---

## 5) Barnes-Hut Force Computation

**Where:** `Octree::computeGravityForce`, solver `computeGravityForce`

For each particle, tree is traversed stacklessly:
- Compute node size `s` and distance `d` to node center of mass.
- If node is leaf or opening criterion passes (`s^2 < theta * d^2`), use node as approximation.
- Else descend into children.

Softening is applied in force denominator to avoid numerical blow-up at very small distances.

### Parallelism
- `seq`: force loop over particles is single-threaded.
- `par`: force loop is `#pragma omp parallel for schedule(dynamic)`.

---

## 6) Time Integration

**Where:** `ParticleSystem::updateParticlePosition`

Leapfrog-like update per particle:
- velocity half-step
- position full-step
- acceleration update from force
- velocity half-step

### Parallelism
- `seq`: single-thread loop.
- `par`: OpenMP parallel loop.

---

## Complexity Notes

- Theoretical Barnes-Hut behavior: around `O(n log n)` per step.
- Practical speed depends on particle distribution, theta, and hardware.
- In this project, `-m par` is intended for better performance at medium/high particle counts.

---

## Related Files

- Solver entry points:
  - `src/ParticleSolver/ParticleSolverBHutCPUSeq/ParticleSolverBHutCPUSeq.cpp`
  - `src/ParticleSolver/ParticleSolverBHutCPUParallel/ParticleSolverBHutCPUParallel.cpp`
- Octree core:
  - `src/Octree/Octree.cpp`
  - `src/Octree/ParallelOctreeCPU.cpp`
  - `src/Octree/Node/Node.cpp`
- Data/integration:
  - `src/ParticleSystem/ParticleSystem.cpp`
