#include "volatility/implied_vol.h"
#include "volatility/vol_surface.h"
#include <iostream>
#include <cmath>
#include <cassert>
#include <vector>

using namespace quant::pricing;
using namespace quant::volatility;

void test_newton_raphson() {
    double S = 100.0;
    double K = 105.0;
    double T = 1.0;
    double r = 0.05;
    double expected_vol = 0.25;

    double target_price = black_scholes_price(S, K, T, r, expected_vol, OptionType::Call);
    double iv = compute_implied_vol(target_price, S, K, T, r, OptionType::Call);

    assert(std::abs(iv - expected_vol) < 1e-4);
    std::cout << "test_newton_raphson passed.\n";
}

void test_vol_surface() {
    std::vector<double> strikes = {90.0, 100.0, 110.0};
    std::vector<double> maturities = {0.5, 1.0};
    
    std::vector<std::vector<double>> grid = {
        {0.20, 0.18, 0.22},
        {0.25, 0.23, 0.28}
    };

    VolatilitySurface surface(strikes, maturities, grid);

    assert(std::abs(surface.get_vol_for(100.0, 1.0) - 0.23) < 1e-6);
    assert(std::abs(surface.get_vol_for(95.0, 1.0) - 0.24) < 1e-6);
    assert(std::abs(surface.get_vol_for(105.0, 0.75) - 0.2275) < 1e-6);

    std::cout << "test_vol_surface passed.\n";
}

int main() {
    test_newton_raphson();
    test_vol_surface();
    std::cout << "All volatility tests passed!\n";
    return 0;
}
