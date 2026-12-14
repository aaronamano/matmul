[![CodSpeed](https://img.shields.io/endpoint?url=https://codspeed.io/badge.json)](https://app.codspeed.io/aaronamano/matmul?utm_source=badge)

# About
Matrix multiplication in C++ not entirely vibecoded by AI. This multiplies two matrices A and B then returns a result.

# What it does
The user enters 4 numbers: number of rows for matrix A, number of columns for matrix A, number of rows for matrix B, number of columns for matrix B. The program creates matrices A and B based on the dimensions the user inputs. Each cell in matrices A and B is filled with values ranging from 0-9 to prevent integer overflow. A result matrix filled with 0s as placeholders. Then the program takes those matrices, A and B, performs matrix multiplication and fills in the cells for the result matrix.

The program prints out the result of each cell performed by matmul and overall prints the output as a matrix like shape.

# How to run
```
make main
./main
```

# Benchmarks
The `matmul` function is benchmarked with [CodSpeed](https://codspeed.io) on every pull request and every push to `main` (see `.github/workflows/codspeed.yml`). The benchmarks live in `benches/bench_matmul.cpp` and use Google Benchmark through CodSpeed's compatibility layer. They cover test cases B, C, D, F and G below.

Run them locally with CMake:
```bash
cmake -B build -DCODSPEED_MODE=simulation
cmake --build build --target bench_matmul -j
codspeed run -m simulation -- ./build/bench_matmul
```
Leave out `-DCODSPEED_MODE=simulation` and run `./build/bench_matmul` directly to get regular Google Benchmark timings.

# What the program prints out
**sample input:**
```
Enter number of rows for A: 2
Enter number of columns for A: 3
Enter number of rows for B: 3
Enter number of columns for B: 2
```
**sample output:**
```
10 13 
28 40 

Compute time: 0.048 ms
Throughput: 0.001 GOP/s
```

# Profiling
- **compute time** determines how long the matrix multiplication took, measured as **ms** (milliseconds)
- **throughput** determines how many per billion artihmetic operations were performed, measured as **GOP/s** (giga operations per second)

# Testing
**Matrices to experiment with:**
Test | Purpose | A dimensions | B dimensions |
|---|---|---|---|
| A | Check results manually | 2 × 3 | 3 × 2 |
| B | Small baseline | 64 × 64 | 64 × 64 |
| C | Performance scaling | 256 × 256 | 256 × 256 |
| D | Medium workload | 512 × 512 | 512 × 512 |
| E | Large workload | 1024 × 1024 | 1024 × 1024 |
| F | Rectangular case | 256 × 1024 | 1024 × 128 |
| G | Uneven dimensions for future tiling | 511 × 513 | 513 × 509 |
| H | Large matrix 1 | 2048 x 2048 | 2048 x 2048 |
| I | Large matrix 2 | 3072 x 3072 | 3072 x 3072 |
| J | Large matrix 3 | 4096 x 4096 | 4096 x 4096 |

## Calculations
**Equations:**
- *Speedup = baseline time / optimized time*
- *Time reduction (%) = (1 − optimized time / baseline time) × 100*

## Test Results (Baseline)
- i→j→k loop
- 2D vectors

Test | Compute time (ms) | Throughput (GOP/s)
|---|---|---|
| A | 0.001 | 0.052 |
| B | 4.972 | 0.105 |
| C | 140.346 | 0.239 |
| D | 1099.662 | 0.244 |
| E | 9173.598 | 0.234 |
| F | 273.940 | 0.245 |
| G | 1090.925 | 0.245 |
| H | 86510.474 | 0.199 |
| I | 465155.317 | 0.125 |
| J | 1290300.606 | 0.107 |

## Test Results (Optimized v1)
- i→k→j loop
- flattened to 1D vectors

Test | Compute time (ms) | Throughput (GOP/s) | Speedup | Compute time reduction |
|---|---|---|---|---|
| A | 0.001 | 0.052 | N/A | N/A |
| B | 2.920 | 0.180 | 1.7x | 41.27% |
| C | 94.365 | 0.356 | 1.49x | 32.76% |
| D | 672.164 | 0.399 | 1.64x | 38.87% |
| E | 5265.296 | 0.408 | 1.74x | 42.60% |
| F | 172.456 | 0.389 | 1.59x | 37.05% |
| G | 675.246 | 0.395 | 1.62x | 38.10% |
| H | 41983.746 | 0.409 | 2.06x | 51.47% |
| I | 140689.965 | 0.412 | 3.31x | 69.75% |
| J | 333639.537 | 0.412 | 3.87x | 74.14% |

## Test Results (Optimized v2)
- built upon Optimized v1
- SIMD (single instruction multiple data)
- tiling

Compile the program using:
```bash
c++ -std=c++17 -O3 -march=native \
  -Rpass=loop-vectorize -Rpass-missed=loop-vectorize \
  main.cpp -o main
```

Test | Compute time (ms) | Throughput (GOP/s) | Speedup | Compute time reduction | Speedup (comparison to Optimized v1) | Compute time reduction (comparison to Optimized v1) |
|---|---|---|---|---|---|---|
| A | 0.001 | 0.036 | N/A | N/A | N/A | N/A |
| B | 0.057 | 9.138 | 87.23x | 98.85% | 51.23x | 98.05% |
| C | 4.903 | 6.843 | 28.62x | 96.51% | 19.25x | 94.80% |
| D | 30.749 | 8.730 | 35.76x | 97.20% | 21.86x | 95.43% |
| E | 277.333 | 9.446 | 33.08x | 96.98% | 18.99x | 94.73% |
| F | 8.197 | 8.187 | 33.42x | 97.01% | 21.04x | 95.25% |
| G | 33.998 | 7.849 | 32.09x | 96.88% | 19.86x | 94.97% |
| H | 2192.809 | 7.835 | 39.45x | 97.47% | 19.15x | 94.78% |
| I | 5850.149 | 9.911 | 79.51x | 98.74% | 24.05x | 95.84% |
| J | 18626.936 | 7.379 | 69.27x | 98.56% | 17.91x | 94.42% |

## Test results (Optimized v3)
- built upon Optimized v1 and v2
- multithreading

Compile the program using:
```bash
c++ -std=c++17 -O3 -march=native -pthread \
  -Rpass=loop-vectorize -Rpass-missed=loop-vectorize \
  main.cpp -o main
```

Test | Compute time (ms) | Throughput (GOP/s) | Speedup | Compute time reduction | Speedup (comparison to Optimized v1) | Compute time reduction (comparison to Optimized v1) | Speedup (comparison to Optimized v2) | Compute time reduction (comparison to Optimized v2) |
|---|---|---|---|---|---|---|---|---|
| A | N/A | N/A | N/A | N/A | N/A | N/A | N/A | N/A |
| B | N/A | N/A | N/A | N/A | N/A | N/A | N/A | N/A |
| C | 1.685 | 19.908 | 83.29x | 98.80% | 56.00x | 98.21% | 2.91x | 65.63% |
| D | 13.834 | 19.405 | 79.49x | 98.74% | 48.59x | 97.94% | 2.22x | 55.01% |
| E | 52.392 | 40.989 | 175.10x | 99.43% | 100.50x | 99.00% | 5.29x | 81.11% |
| F | 3.172 | 21.155 | 86.36x | 98.84% | 54.37x | 98.16% | 2.58x | 61.30% |
| G | 10.880 | 24.528 | 100.27x | 99.00% | 62.06x | 98.39% | 3.12x | 68.00% |
| H | 580.474 | 29.596 | 149.03x | 99.33% | 72.33x | 98.62% | 3.78x | 73.53% |
| I | 1646.270 | 35.220 | 282.55x | 99.65% | 85.46x | 98.83% | 3.55x | 71.86% |
| J | 5472.832 | 25.113 | 235.76x | 99.58% | 60.96x | 98.36% | 3.40x | 70.62% |

*Test A and B are omitted because the matrices are small. Optimized v3 works on larger matrices and is better for seeing significant changes compared to smaller matrices*