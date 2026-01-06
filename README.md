Graph Explorer --- Parallel & GPU Graph Traversal Benchmarks (C++)
================================================================

Overview
--------

**Graph Explorer** is a **performance-oriented C++ benchmark project** that evaluates different graph traversal strategies on large directed graphs.

The project compares:

-   **Sequential BFS**

-   **CPU-parallel BFS**

-   **CPU-parallel DFS**

-   **GPU-accelerated BFS (CSR-based)**

The focus is on **execution models, memory layout, and scalability**, rather than feature completeness.

This repository is intended as a **case study in parallelism and performance engineering**, not as a production graph library.

* * * * *

Key Features
------------

-   Modern **C++20**

-   **Intel TBB** for CPU parallelism

-   **CUDA** for GPU BFS

-   CSR (Compressed Sparse Row) graph representation

-   Real dataset benchmarking

-   Clear performance metrics and timing

* * * * *

Traversal Implementations
-------------------------

### 1\. Sequential BFS

Baseline single-threaded BFS used for comparison.

* * * * *

### 2\. Parallel BFS (CPU)

-   Uses Intel TBB

-   Can be forced into sequential mode for fair benchmarking

-   Highlights parallel work distribution overheads

* * * * *

### 3\. Parallel DFS (CPU)

-   Parallel depth-first traversal

-   Explores large reachability cones efficiently

* * * * *

### 4\. GPU BFS

-   Graph converted to **CSR**

-   BFS executed on the GPU

-   GPU logic compiled as a separate CUDA static library

-   Designed to minimize host-device transfers

* * * * *

Graph Model
-----------

-   Directed graph

-   Nodes and edges represented explicitly

-   Traversals start from **root nodes** (nodes with zero in-degree)

-   For benchmark stability, only the **first root node** is traversed

* * * * *

Metrics Collected
-----------------

For each traversal method, the following are reported:

-   **Max cone size** --- largest reachable subgraph

-   **Min cone size** --- smallest reachable subgraph

-   **Average cone size**

-   **Execution time**

These metrics help analyze both **performance** and **graph structure effects**.

* * * * *

Project Structure
-----------------

`.
├── CMakeLists.txt
├── Makefile
├── build/
├── datasets/
│   ├── soc-Epinions1.txt
│   └── wiki-Vote.txt
└── src/
    ├── main.cpp
    ├── graph.cpp
    ├── graph.h
    ├── parallel_bfs.cpp
    ├── parallel_bfs_gpu.cpp
    ├── parallel_dfs_parallel_do.cpp
    └── gpu_bfs.cu`

* * * * *

Build System
------------

The project uses **CMake** with a thin **Makefile wrapper** for convenience.

### CMake Highlights

-   C++ standard: **C++20**

-   CUDA enabled explicitly

-   GPU BFS compiled as a **static CUDA library**

-   Intel TBB used for CPU parallelism

`enable_language(CUDA)
set(CMAKE_CXX_STANDARD 20)
find_package(TBB REQUIRED)
add_library(gpu_bfs STATIC src/gpu_bfs.cu)`

* * * * *

Dependencies
------------

### Required

-   **CMake ≥ 3.16**

-   **GCC 12** (used as CUDA host compiler)

-   **CUDA Toolkit**

-   **Intel TBB**

On Debian / Ubuntu:

`sudo apt install cmake g++-12 nvidia-cuda-toolkit libtbb-dev`

* * * * *

Dataset Configuration
---------------------

The dataset path is provided via an environment variable and is already set in the `Makefile`:

`export DATASET_PATH = ./datasets/soc-Epinions1.txt`

You can switch datasets by editing the Makefile or exporting manually:

`export DATASET_PATH=./datasets/wiki-Vote.txt`

* * * * *

Build & Run
-----------

### Build

From the project root:

`make`

This will:

1.  Create the `build/` directory

2.  Run CMake configuration

3.  Compile the project with parallel jobs

* * * * *

### Run

`make run`

Equivalent to:

`./build/graph_explorer`

* * * * *

### Clean

`make clean`

Removes all build artifacts.

* * * * *

Example Output
--------------

`[INFO]: Graph created in 1.38s

== Graph gpu bfs ==
| Max cone size: 152304
| Min cone size: 152304
| Avg cone size: 3046
[INFO]: Graph gpu bfs printed in 0.21s

== Graph bfs parallel ==
[INFO]: Graph bfs parallel printed in 0.46s

== Graph bfs sequential ==
[INFO]: Graph bfs sequential printed in 1.02s`

* * * * *

Design Notes
------------

-   CSR ensures **contiguous memory access**, especially important for GPU traversal

-   Traversals are intentionally minimal to reduce framework overhead

-   CPU and GPU implementations are separated for clean comparison

-   Timing is measured using `std::chrono`

* * * * *

Limitations
-----------

-   No dynamic graph updates

-   No deletion or resizing during traversal

-   Limited error handling (benchmark-oriented)

-   GPU BFS assumes sufficient device memory

* * * * *

Motivation
----------

This project was created to:

-   compare **CPU vs GPU graph traversal**

-   study **parallel traversal trade-offs**

-   explore **data-layout-driven performance**

-   serve as a **modern C++ performance case study**

* * * * *

Future Work
-----------

-   Multi-source BFS

-   Improved GPU load balancing

-   Memory footprint analysis

-   Comparison against existing graph libraries

-   More detailed profiling (cache misses, occupancy)

* * * * *

Reviewer Summary
----------------

This repository demonstrates:

-   Modern CMake usage

-   CUDA + C++ integration

-   Parallel algorithms with Intel TBB

-   Performance-driven design and benchmarking