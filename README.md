# EmuCut-Core

**EmuCut-Core** is a high-performance, multithreaded logic netlist optimizer, graph partitioner, and topological scheduler written in modern C++20. It models the core compilation stages of hardware emulation platforms such as the **Cadence Palladium Platform**, mapping gate-level netlists onto multi-domain emulation processors.

---

## Key Features & Architecture

1. **DAG Netlist Representation (`NetlistGraph`)**
   - Direct Acyclic Graph representing primitive logic gates (`AND`, `OR`, `XOR`, `NOT`, `FLOP`) and nets.
   - Directed fanin/fanout pointer tracking for traversal and cone-of-logic extraction.

2. **Topological Levelization & Scheduling (`Scheduler`)**
   - Kahn’s algorithm implementation for evaluating logic depth and critical path propagation.
   - Levelized multithreaded validation pass using standard C++ threads (`std::thread`) ensuring race-free dependency order.

3. **Min-Cut Bi-Partitioning (`Partitioner`)**
   - Heuristic boundary-gain optimization (Fiduccia-Mattheyses / Kernighan-Lin model) to minimize inter-core routing cuts across emulator domains while enforcing balance constraints.

---

## Build & Execution

### Requirements
- Linux / POSIX environment
- C++20 compliant compiler (`GCC 11+` or `Clang 13+`)
- CMake 3.20+
- GDB (for debugging)

### Commands
```bash
mkdir -p build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)
./emucut


gdb ./emucut
(gdb) break Partitioner::run_bipartition
(gdb) run
(gdb) print node->name

