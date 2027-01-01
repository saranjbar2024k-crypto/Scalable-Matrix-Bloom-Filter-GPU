# Scalable Matrix Bloom Filter on GPU (CUDA)

Implementation and benchmarking of a **Bloom Filter** accelerated with **NVIDIA CUDA** for **DNA Sequence Alignment / Membership Queries**, comparing sequential CPU execution against parallel GPU execution.

## Project Structure
- `gpguBloom/` — CUDA implementation (`Bloom.h`, `bloom.cu`, `gpumain.cpp`)
- `regularBloom/` — Sequential CPU baseline (`Hash.h`, `Hash.cpp`, `main.cpp`)
- `misc/` — Argument parsing, data loading, and random data generation utilities
- `benchmark_results.png` — Execution time comparison chart on DNA sequence datasets

## Requirements & Compilation
Requires `g++` and the NVIDIA CUDA Toolkit (`nvcc`).

```bash
mkdir -p bin data/reg/result
g++ -O3 -c regularBloom/main.cpp -o bin/main.o
g++ -O3 -c misc/ParseArgs.cpp -o bin/ParseArgs.o
g++ -O3 -c misc/RandomGenerator.cpp -o bin/RandomGenerator.o
g++ -O3 -c misc/ParseData.cpp -o bin/ParseData.o
g++ -O3 -c regularBloom/Hash.cpp -o bin/Hash.o
g++ -O3 bin/main.o bin/ParseArgs.o bin/RandomGenerator.o bin/Hash.o bin/ParseData.o -o bin/main.exe

nvcc -O3 -c gpguBloom/bloom.cu -o bin/bloom.o
nvcc -O3 -o bin/gpuMain.exe gpguBloom/gpumain.cpp bin/ParseArgs.o bin/RandomGenerator.o bin/ParseData.o bin/bloom.o
