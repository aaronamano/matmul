#pragma once

#include <algorithm>
#include <thread>
#include <vector>

/*
after initializing row and col dimensions for matrix A and B
these will be passed by reference to the createMatrix function that construct matrix A and B
*/
inline std::vector<int> createMatrix(int &n, int &m)
{
  std::vector<int> matrix(n * m);

  for (int value = 0; value < n * m; value++)
  {
    // fills in values ranging only from 0-9
    matrix[value] = value % 10;
  }

  return matrix;
}

// after creating matrix A, B, and result, these will be passed by reference to matmul
inline void matmul(int &rowA, int &colA, int &colB, const std::vector<int> &matrixA, const std::vector<int> &matrixB, std::vector<int> &resultMatrix)
{
  using namespace std;

  // defines the tile size so each tile has a max of 32 rows and columns
  constexpr int tileSize = 32;

  // calculates how many groups of rows are needed for processing
  const int tileRows = (rowA + tileSize - 1) / tileSize;

  // no groups of rows to process
  if (tileRows == 0)
  {
    return;
  }


  /*
  determines how many available hardware threads it supports.
  u is an unsigned integer.
  it should support at least 1 thread otherwise 0.
  */
  const unsigned available = max(1u, thread::hardware_concurrency());

  /*
  chooses the least number of necessary threads to do the work.
  ensures that extra threads aren't being used.
  */
  const int threadCount = min(tileRows, static_cast<int>(available));

  /*
  each worker does the matmul for their designated tile.
  a lambda here is defined where a function can be stored in a variable.
  'auto' lets the compiler determine the lambda's type.
  [&] gives the lambda access to surrounding variables by reference, including the matrices and dimensions.
  */
  auto worker = [&](int firstTile, int lastTile)
  {
    for (int tile = firstTile; tile < lastTile; ++tile)
    {
      const int ii = tile * tileSize;
      const int iEnd = min(ii + tileSize, rowA);
      for (int jj = 0; jj < colB; jj += tileSize)
      {
        // jEnd limits the columns of B and C
        // use min() to keep the tile inside the matrix and avoid out of bounds
        const int jEnd = min(jj + tileSize, colB);

        for (int kk = 0; kk < colA; kk += tileSize)
        {
          // kEnd limits the shared dimension: columns of A and rows of B
          // use min() to keep the tile inside the matrix and avoid out of bounds
          const int kEnd = min(kk + tileSize, colA);

          // update one tile of C using tiles of A and B
          for (int i = ii; i < iEnd; ++i)
          {
            // selects a result row
            int *cRow = resultMatrix.data() + i * colB;

            for (int k = kk; k < kEnd; ++k)
            {
              // selects a value of A and the corresponding row of B
              const int a = matrixA[i * colA + k];         // holds the value of A[i,k];
              const int *bRow = matrixB.data() + k * colB; // points to row k of B. That single value of A will multiply several values across this row of B

              // contiguous accesses allow SIMD vectorization
              for (int j = jj; j < jEnd; ++j)
              {
                // updates neighboring result calls
                cRow[j] += a * bRow[j]; // equivalent to C[i,j] += A[i,k] * B[k,j]
              }
            }
          }
        }
      }
    }
  };

  // create vector to hold the worker thread objects
  vector<thread> threads;

  // allocated vector capacity/memory for the threads that will be created
  threads.reserve(threadCount - 1);

  // loop through the thread count
  for (int t = 1; t < threadCount; ++t)
  {
    // calculate starting tile
    const int firstTile = t * tileRows / threadCount;

    // calculate ending tile
    const int lastTile = (t + 1) * tileRows / threadCount;

    // creates a thread object directly inside the vector and starts a new thread executing
    threads.emplace_back(worker, firstTile, lastTile);
  }

  // runs the first share of its matmul on the calling thread
  worker(0, tileRows / threadCount);

  /*
  waits for every worker thread to finish before matmul returns.
  auto &thread refers to each thread object in the vector without copying it.
  join() waits for that particular thread if it's still running.
  every worker runs concurrently since they have their own unique tiles and rows and such.
  */
  for (auto &thread : threads)
  {
    thread.join();
  }
}
