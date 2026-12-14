#include <algorithm>
#include <vector>

#include <benchmark/benchmark.h>

#include "../matmul.hpp"

// Args: rows of A, columns of A (= rows of B), columns of B.
// The shapes follow the test cases listed in the README.
static void BM_matmul(benchmark::State &state)
{
  int rowA = static_cast<int>(state.range(0));
  int colA = static_cast<int>(state.range(1));
  int colB = static_cast<int>(state.range(2));

  const std::vector<int> matrixA = createMatrix(rowA, colA);
  const std::vector<int> matrixB = createMatrix(colA, colB);
  std::vector<int> resultMatrix(rowA * colB, 0);

  for (auto _ : state)
  {
    // matmul accumulates into the result, so start each iteration from zero
    std::fill(resultMatrix.begin(), resultMatrix.end(), 0);
    matmul(rowA, colA, colB, matrixA, matrixB, resultMatrix);
    benchmark::DoNotOptimize(resultMatrix.data());
    benchmark::ClobberMemory();
  }
}

BENCHMARK(BM_matmul)
    ->ArgNames({"rowA", "colA", "colB"})
    ->Args({64, 64, 64})       // B: small baseline
    ->Args({256, 256, 256})    // C: performance scaling
    ->Args({512, 512, 512})    // D: medium workload
    ->Args({256, 1024, 128})   // F: rectangular case
    ->Args({511, 513, 509})    // G: uneven dimensions (partial tiles)
    ->Unit(benchmark::kMillisecond);

BENCHMARK_MAIN();
