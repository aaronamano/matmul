#include <vector>
#include <iostream>
#include <chrono>
#include <iomanip>
using namespace std;

// function prototypes
vector<int> createMatrix(int &n, int &m);
void matmul(int &rowA, int &colA, int &colB, const vector<int> &matrixA, const vector<int> &matrixB, vector<int> &resultMatrix);

int main()
{
  // initialize dimensions for matrix A and B
  int rowA, colA, rowB, colB;

  // prompt user to input number of rows and columns for A and B
  cout << "Enter number of rows for A: ";
  cin >> rowA;

  cout << "Enter number of columns for A: ";
  cin >> colA;

  cout << "Enter number of rows for B: ";
  cin >> rowB;
  while (colA != rowB)
  {
    cout << "Re-enter number of rows for B: ";
    cin >> rowB;
  }

  cout << "Enter number of columns for B: ";
  cin >> colB;

  // create matrices A, B, and result
  const vector<int> matrixA = createMatrix(rowA, colA);
  const vector<int> matrixB = createMatrix(rowB, colB);
  vector<int> resultMatrix = vector<int>(rowA * colB, 0);

  // start recording time
  const auto start = chrono::steady_clock::now();

  // perform matmul
  matmul(rowA, colA, colB, matrixA, matrixB, resultMatrix);

  // stop recording time
  const auto end = chrono::steady_clock::now();

  // calculate how long the entire matmul operation took
  const double seconds = chrono::duration<double>(end - start).count();
  // each inner iteration performs one multiply and one add, so 2 operations
  // these are integer operations, so report GOP/s, not GFLOP/s.
  const double operations = 2.0 * rowA * colA * colB;
  // calculates GOP (giga operations per second)
  const double gops = seconds > 0.0 ? operations / seconds / 1e9 : 0.0;

  /*
  // print out results
  for (int i = 0; i < rowA; i++)
  {
    for (int j = 0; j < colB; j++)
    {
      cout << resultMatrix[i * colB + j] << " ";
    }
    cout << "\n";
  }
  */

  cout << endl;
  // print out ms (this is converted from s to ms) and throughput
  cout << fixed << setprecision(3) << "\nCompute time: " << seconds * 1000.0 << " ms\n"
       << "Throughput: " << gops << " GOP/s\n";

  return 0;
}

// after initializing row and col dimensions for matrix A and B
// these will be passed by reference to the createMatrix function that construct matrix A and B
vector<int> createMatrix(int &n, int &m)
{
  vector<int> matrix(n * m);

  for (int value = 0; value < n * m; value++)
  {
    // fills in values ranging only from 0-9
    matrix[value] = value % 10;
  }

  return matrix;
}

// after creating matrix A, B, and result, these will be passed by reference to matmul
void matmul(int &rowA, int &colA, int &colB, const vector<int> &matrixA, const vector<int> &matrixB, vector<int> &resultMatrix)
{
  // define how many tiles you want to split into
  constexpr int tileSize = 32;

  for (int ii = 0; ii < rowA; ii += tileSize)
  {
    // iEnd limits the rows of A and C
    // use min() to keep the tile inside the matrix and avoid out of bounds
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
}