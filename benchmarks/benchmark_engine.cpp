#include "engine/options_engine.h"
#include <iostream>
#include <vector>
#include <chrono>
#include <random>

using namespace quant::engine;
using namespace quant::pricing;

void run_benchmarks() {
    constexpr size_t NUM_OPTIONS = 1'000'000;
    std::cout << "Generating " << NUM_OPTIONS << " random options for benchmarking...\n";

    std::vector<OptionInput> inputs(NUM_OPTIONS);
    std::mt19937 gen(42); // deterministic seed for comparability
    std::uniform_real_distribution<> d_S(50.0, 150.0);
    std::uniform_real_distribution<> d_K(50.0, 150.0);
    std::uniform_real_distribution<> d_T(0.1, 3.0);
    std::uniform_real_distribution<> d_r(0.01, 0.1);
    std::uniform_real_distribution<> d_sigma(0.1, 0.5);
    std::bernoulli_distribution d_type(0.5);

    for (size_t i = 0; i < NUM_OPTIONS; ++i) {
        inputs[i] = {
            d_S(gen), d_K(gen), d_T(gen), d_r(gen), d_sigma(gen),
            d_type(gen) ? OptionType::Call : OptionType::Put
        };
    }

    OptionsEngine engine;

    // --- Pricing Benchmark ---
    std::cout << "\n--- Batch Pricing Benchmark ---\n";
    // Single-threaded batch processing
    auto start = std::chrono::high_resolution_clock::now();
    auto results_st = engine.batch_price(inputs, false);
    auto end = std::chrono::high_resolution_clock::now();
    
    auto duration_st = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "[Single-Threaded] Priced " << NUM_OPTIONS << " options in " << duration_st << " ms.\n";
    std::cout << "Throughput: " << (NUM_OPTIONS / (duration_st / 1000.0)) << " ops/sec.\n";

    // Multi-threaded batch processing
    start = std::chrono::high_resolution_clock::now();
    auto results_mt = engine.batch_price(inputs, true);
    end = std::chrono::high_resolution_clock::now();
    
    auto duration_mt = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "[Multi-Threaded]  Priced " << NUM_OPTIONS << " options in " << duration_mt << " ms.\n";
    std::cout << "Throughput: " << (NUM_OPTIONS / (duration_mt / 1000.0)) << " ops/sec.\n";
    std::cout << "Speedup factor: " << static_cast<double>(duration_st) / std::max<double>(1.0, duration_mt) << "x\n";


    // --- Implied Vol Benchmark ---
    std::cout << "\n--- Batch Implied Vol Benchmark ---\n";
    // Using the prices derived above as "market prices"
    std::vector<double> market_prices = results_st; // Known to be accurate

    start = std::chrono::high_resolution_clock::now();
    auto iv_results_mt = engine.batch_implied_vol(inputs, market_prices, true);
    end = std::chrono::high_resolution_clock::now();

    auto duration_iv = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "[Multi-Threaded] Solved IV for " << NUM_OPTIONS << " options in " << duration_iv << " ms.\n";
    std::cout << "Throughput: " << (NUM_OPTIONS / (duration_iv / 1000.0)) << " ops/sec.\n";
}

int main() {
    std::cout << "=== High-Performance Options Pricing Engine ===\n";
    run_benchmarks();
    return 0;
}
