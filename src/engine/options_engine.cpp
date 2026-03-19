#include "engine/options_engine.h"
#include <future>
#include <algorithm>

namespace quant::engine {

    OutputPricing OptionsEngine::price_and_greeks(const OptionInput& in) const noexcept {
        OutputPricing out;
        out.price = pricing::black_scholes_price(in.S, in.K, in.T, in.r, in.sigma, in.type);
        out.greeks = pricing::compute_greeks(in.S, in.K, in.T, in.r, in.sigma, in.type);
        return out;
    }

    std::vector<double> OptionsEngine::batch_price(const std::vector<OptionInput>& inputs, bool parallel) const {
        std::vector<double> results(inputs.size());
        
        auto compute_chunk = [&](size_t start, size_t end) {
            for (size_t i = start; i < end; ++i) {
                const auto& in = inputs[i];
                results[i] = pricing::black_scholes_price(in.S, in.K, in.T, in.r, in.sigma, in.type);
            }
        };

        if (parallel && inputs.size() > 1000) {
            size_t num_threads = std::thread::hardware_concurrency();
            if (num_threads == 0) num_threads = 4;
            
            size_t chunk_size = inputs.size() / num_threads;
            std::vector<std::future<void>> futures;

            for (size_t i = 0; i < num_threads; ++i) {
                size_t start = i * chunk_size;
                size_t end = (i == num_threads - 1) ? inputs.size() : start + chunk_size;
                futures.push_back(std::async(std::launch::async, compute_chunk, start, end));
            }

            for (auto& f : futures) {
                f.wait();
            }
        } else {
            compute_chunk(0, inputs.size());
        }

        return results;
    }

    std::vector<double> OptionsEngine::batch_implied_vol(const std::vector<OptionInput>& inputs, 
                                                         const std::vector<double>& market_prices,
                                                         bool parallel) const {
        std::vector<double> results(inputs.size());
        
        auto compute_chunk = [&](size_t start, size_t end) {
            for (size_t i = start; i < end; ++i) {
                const auto& in = inputs[i];
                results[i] = volatility::compute_implied_vol(market_prices[i], in.S, in.K, in.T, in.r, in.type);
            }
        };

        if (parallel && inputs.size() > 1000) {
            size_t num_threads = std::thread::hardware_concurrency();
            if (num_threads == 0) num_threads = 4;
            
            size_t chunk_size = inputs.size() / num_threads;
            std::vector<std::future<void>> futures;

            for (size_t i = 0; i < num_threads; ++i) {
                size_t start = i * chunk_size;
                size_t end = (i == num_threads - 1) ? inputs.size() : start + chunk_size;
                futures.push_back(std::async(std::launch::async, compute_chunk, start, end));
            }

            for (auto& f : futures) {
                f.wait();
            }
        } else {
            compute_chunk(0, inputs.size());
        }

        return results;
    }

} // namespace quant::engine
