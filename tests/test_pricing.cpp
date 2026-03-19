#include "pricing/black_scholes.h"
#include "pricing/greeks.h"
#include <iostream>
#include <cmath>
#include <cassert>

using namespace quant::pricing;

void test_black_scholes() {
    double S = 100.0;
    double K = 100.0;
    double T = 1.0;
    double r = 0.05;
    double sigma = 0.2;

    double call_price = black_scholes_price(S, K, T, r, sigma, OptionType::Call);
    double put_price = black_scholes_price(S, K, T, r, sigma, OptionType::Put);

    // Known BS values for this setup: C = 10.45058, P = 5.57352
    assert(std::abs(call_price - 10.450583) < 1e-4);
    assert(std::abs(put_price - 5.573526) < 1e-4);

    // Call-Put parity check: C - P = S - K * exp(-rT)
    double parity_lhs = call_price - put_price;
    double parity_rhs = S - K * std::exp(-r * T);
    
    assert(std::abs(parity_lhs - parity_rhs) < 1e-6);
    std::cout << "test_black_scholes passed.\n";
}

void test_greeks() {
    double S = 100.0;
    double K = 100.0;
    double T = 1.0;
    double r = 0.05;
    double sigma = 0.2;

    Greeks call_greeks = compute_greeks(S, K, T, r, sigma, OptionType::Call);

    // Known Greeks for this setup
    assert(std::abs(call_greeks.delta - 0.63683) < 1e-4);
    assert(std::abs(call_greeks.gamma - 0.01876) < 1e-4);
    assert(std::abs(call_greeks.vega - 37.52403) < 1e-3);
    assert(std::abs(call_greeks.theta - (-6.41402)) < 1e-3);
    
    std::cout << "test_greeks passed.\n";
}

int main() {
    test_black_scholes();
    test_greeks();
    std::cout << "All pricing tests passed!\n";
    return 0;
}
