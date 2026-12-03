# MonsterCX4

**MonsterCX4** is an experimental, independent PlayStation 4 emulation research project for Windows 10/11 x64.

## Goals
- Host compatibility with x86-64 CPUs without requiring AVX/AVX2.
- Research low-memory operation, targeting 4 GB host RAM as a constraint, not a guarantee that PS4 games will run in 4 GB.
- Portable Windows distribution when usable.
- Incremental CPU, memory, GPU, kernel, filesystem and game-loading development.

## Version 0.1b — foundation
Implemented:
- CMake C++17 project structure.
- Host CPU architecture and logical-thread detection.
- Bounded internal memory-reservation helper.
- Unit test for memory reservations.
- Windows x64 CI workflow (build and test).

Not implemented:
- PS4 AMD Jaguar CPU emulation.
- AMD GCN GPU and graphics backends.
- Orbis OS/kernel and system libraries.
- ELF/SELF/PKG game loading.
- Audio, controllers, save states or commercial game compatibility.

Build and test success will only be claimed after a passing CI run.

## Build on Windows
Install CMake and Visual Studio 2022 Build Tools with the C++ workload:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

A 4 GB RAM target is highly restrictive for PS4 emulation. Actual compatibility and performance require measurement on real hardware.


## Memory stability and anti-stutter workstream (project-wide)
This is a permanent development priority for the 4 GB RAM research target. The goal is to reduce memory-pressure freezes, allocation spikes, and avoidable crashes; it is not a guarantee that every PS4 title can run within 4 GB.

Planned and tracked work:
- Establish a host-memory budget and configurable safety reserve; never assume all physical RAM is available to the emulator.
- Track process working set, committed memory, allocation failures, and subsystem memory use.
- Add bounded allocation pools, reuse buffers, and avoid repeated large allocations in frame-critical paths.
- Add back-pressure and graceful degradation under pressure (reduce optional caches and background work before disrupting emulation).
- Implement cache limits, least-recently-used eviction, and explicit cache cleanup.
- Stream large assets where possible rather than loading everything at once.
- Detect allocation failures and report actionable diagnostics instead of silently continuing with invalid state.
- Keep memory-pressure handling coordinated across CPU, GPU, shader/pipeline caches, audio, filesystem, UI, and save-state subsystems.
- Add stress tests for fragmentation, allocation failure, repeated load/unload, long sessions, and low-memory conditions.
- Measure frame-time spikes and memory usage before/after each optimization; do not label an optimization successful without test evidence.

Status: requirements recorded; these optimizations are not yet implemented or validated unless separately listed in the implementation status above.


## Memory manager progress
The core memory helper now tracks a fixed allocation budget, rejects reservations that exceed the remaining budget, supports releasing a matching reservation, and reports current usage, available capacity, and high-water usage. Unit tests cover limit rejection, release, reset, and high-water tracking.

This is bookkeeping for MonsterCX4-owned allocations only; it is not yet an operating-system-wide RAM monitor, a PS4 guest-memory implementation, or a complete anti-stutter solution. Pool allocators, cache eviction, streaming, pressure-based quality reduction, and long-session stress tests remain future work.


## Aggressive memory management (permanent project-wide priority)
MonsterCX4 will use an actively managed, pressure-aware memory policy across the emulator. "Aggressive" means reclaiming and reusing memory promptly, enforcing budgets, and preventing uncontrolled growth; it does **not** mean consuming all available system RAM or starving Windows and other applications.

Policy and planned implementation:
- Maintain a configurable OS safety reserve and a hard cap for the emulator's host-side working budget.
- Recalculate the safe budget from current available physical memory; lower the emulator budget when the host is under pressure and grow it cautiously when headroom returns.
- Give every subsystem (CPU, GPU, shader/pipeline cache, audio, filesystem, UI, game loader, and save states) an explicit budget and report its usage.
- Prefer fixed-size/reusable pools and frame-local arenas for frequent short-lived allocations; avoid heap churn in frame-critical paths.
- Reclaim optional memory in priority order: stale shader/pipeline entries, least-recently-used game assets, thumbnails/covers, and nonessential background buffers.
- Apply back-pressure to asset loading and background jobs when memory pressure rises; stream large files and assets instead of retaining them all.
- Use staged pressure levels (normal, warning, critical): trim caches at warning; pause optional work and reduce nonessential buffering at critical; preserve required emulation state.
- Handle allocation failure safely, emit diagnostics, and avoid continuing with corrupted or partially initialized state.
- Track working set, committed bytes, allocation failures, high-water marks, cache hit/eviction rates, and frame-time spikes.
- Add deterministic unit tests plus low-memory, fragmentation, repeated load/unload, and long-session stress tests.
- Validate every policy on Windows 10/11 x64 and low-memory hardware; compare memory use and frame-time spikes against a baseline.

Current implementation status:
- Implemented: bounded internal reservation accounting, release of matching reservations, usage/available/high-water counters, and host physical-memory query plus safe-budget calculation code.
- Validation: the latest CI attempt for the host-budget tests failed due to malformed test-source formatting; corrected test and warning-cleanup commits were pushed, but their new CI runs must pass before this work is marked validated.
- Not yet implemented: adaptive runtime budget controller, subsystem budgets, reusable pools/arenas, cache eviction, streaming/back-pressure, pressure levels, and stress benchmarks.

This policy is a permanent requirement for every subsequent development version, not a one-off feature.


## Memory pressure controller — initial implementation
Added a deterministic pressure policy with three states:
- Normal: keep optional cache trimming and background-load pausing disabled.
- Warning: request optional-cache trimming.
- Critical: request cache trimming and pause background loading.
- Invalid host-memory telemetry is treated as Critical (fail-safe).

The controller calculates the safe host-side budget using the configured OS reserve and hard cap. It currently produces policy decisions only: cache owners and background-loading systems are not yet wired to execute those actions. Automated tests for all states have been added and are awaiting the latest GitHub Actions result.
