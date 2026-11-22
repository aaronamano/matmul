# About
Matrix multiplication in C++ not entirely vibecoded by AI. This multiplies two matrices A and B then returns a result.

# What it does
The user enters 4 numbers: number of rows for matrix A, number of columns for matrix A, number of rows for matrix B, number of columns for matrix B. The program creates matrices A and B based on the dimensions the user inputs and a result matrix filled with 0s as placeholders. Then the program takes those matrices, A and B, performs matrix multiplication and fills in the cells for the result matrix.

The program prints out the result of each cell performed by matmul and overall prints the output as a matrix like shape.

# How to run
```
make main
./main
```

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
| H | Large matrix 1 | 3072 x 3072 | 3072 x 3072 |
| I | Large matrix 2 | 4096 x 4096 | 4096 x 4096 |
| J | Large matrix 3 | 6144 x 6144 | 6144 x 6144 |

## Test Results (Baseline)
- i→j→k loop
- 2D vectors

Test | Compute time (ms) | Throughput (GOP/s)
|---|---|---|

## Test Results (Optimized)
- i→k→j loop
- flattened, 1D vectors

Test | Compute time (ms) | Throughput (GOP/s)
|---|---|---|