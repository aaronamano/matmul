cmake_minimum_required(VERSION 3.14)
include(FetchContent)

project(matmul LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Optimized build with debug symbols, so CodSpeed flame graphs show function names
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

find_package(Threads REQUIRED)

add_executable(main main.cpp)
target_compile_options(main PRIVATE -O3)
target_link_libraries(main PRIVATE Threads::Threads)

# Benchmarks use CodSpeed's Google Benchmark compatibility layer.
# Configure with -DCODSPEED_MODE=simulation (or walltime) to measure with CodSpeed.
set(BENCHMARK_DOWNLOAD_DEPENDENCIES ON)
set(BENCHMARK_ENABLE_TESTING OFF)
FetchContent_Declare(
  google_benchmark
  GIT_REPOSITORY https://github.com/CodSpeedHQ/codspeed-cpp
  GIT_TAG v3.0.1
  SOURCE_SUBDIR google_benchmark
)
FetchContent_MakeAvailable(google_benchmark)

add_executable(bench_matmul benches/bench_matmul.cpp)
target_compile_options(bench_matmul PRIVATE -O3)
target_link_libraries(bench_matmul PRIVATE benchmark::benchmark Threads::Threads)
