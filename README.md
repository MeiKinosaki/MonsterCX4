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
