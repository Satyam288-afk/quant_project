# High-Performance C++ Options Pricing Engine

A production-grade, high-performance C++17 options pricing engine focused on low latency and multithreaded throughput. It computes European option prices (Black-Scholes), analytical Greeks, Implied Volatility (Newton-Raphson), and handles Volatility Surface interpolations.

## Architecture & Modules

The project is structured modularly following quantitative development standards:

- **Mathematical Utilities (`math/`)**: Fast approximations for Normal PDF and CDF (Abramowitz and Stegun) to minimize CPU cycles.
- **Pricing & Greeks (`pricing/`)**: Closed-form Black-Scholes formulas and analytical Greeks (Delta, Gamma, Vega, Theta, Rho).
- **Volatility Models (`volatility/`)**: 
  - Iterative Newton-Raphson Implied Volatility solver with an automatic fallback to Bisection when Vega is extremely low (prevents divergence).
  - 2D Volatility Surface with bilinear interpolation across Strike and Maturity.
- **Options Engine (`engine/`)**: A high-level wrapper unifying pricing arrays of options in parallel using `std::async` and modern multi-threading.

## Performance Decisions

1. **Header/Source Separation & Inlining**: Core math utilities are lightweight and heavily optimized using `constexpr` and `noexcept`.
2. **Cache-friendly operations**: Arrays of inputs for `batch_price` and `batch_implied_vol` are passed efficiently to utilize sequential memory access patterns.
3. **Multi-Threading**: The batch pricing engine splits workloads into chunks processed by `std::thread::hardware_concurrency()` via `std::async` workers, yielding substantial speedups on large portfolios.
4. **Optimized Approximations**: Used Abramowitz and Stegun for `norm_cdf` (max error < 7.5e-8) bypassing slower `std::erfc` or exact integral routines.
5. **Divergence Prevention**: IV solver uses analytical Vega for the Newton-Raphson step but rigorously checks for bounds to avoid infinite loops, falling back to an unconditionally stable bisection algorithm if necessary.

## How to Build & Run

### Prerequisites
- C++17 compliant compiler (Clang, GCC)
- CMake 3.15+ (optional but recommended)

### Method 1: CMake (Recommended)
```bash
mkdir build && cd build
cmake ..
make
```
This will build `pricing_app`, `run_benchmarks`, and the unit test executables (`test_pricing`, `test_volatility`).

Run:
```bash
./pricing_app
./run_benchmarks
```

### Method 2: Direct Compilation (No CMake)
If CMake is not installed, you can compile directly using Clang or GCC:

**Main App:**
```bash
clang++ -std=c++17 -O3 -pthread -I./include src/math/statistics.cpp src/pricing/black_scholes.cpp src/pricing/greeks.cpp src/volatility/implied_vol.cpp src/volatility/vol_surface.cpp src/engine/options_engine.cpp main.cpp -o pricing_app
./pricing_app
```

**Benchmarks:**
```bash
clang++ -std=c++17 -O3 -pthread -I./include src/math/statistics.cpp src/pricing/black_scholes.cpp src/pricing/greeks.cpp src/volatility/implied_vol.cpp src/volatility/vol_surface.cpp src/engine/options_engine.cpp benchmarks/benchmark_engine.cpp -o run_benchmarks
./run_benchmarks
```

## Testing

Unit tests run Black-Scholes formulas, Greeks, and IV convergence against known valid outputs to ensure numerical correctness.
Compile and run the tests:
```bash
clang++ -std=c++17 -O3 -I./include src/math/statistics.cpp src/pricing/black_scholes.cpp src/pricing/greeks.cpp tests/test_pricing.cpp -o test_pricing
./test_pricing
```
