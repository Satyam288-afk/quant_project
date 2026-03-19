#pragma once
#include "pricing/black_scholes.h"

namespace quant::volatility {

    struct IVSolverParams {
        double tolerance = 1e-6;
        int max_iterations = 100;
        double min_vol = 1e-4;
        double max_vol = 5.0;
    };

    /**
     * @brief Computes the implied volatility using the Newton-Raphson method with Bisection fallback.
     * 
     * @param target_price Observed market price of the option
     * @param S Spot price
     * @param K Strike price
     * @param T Time to maturity (in years)
     * @param r Risk-free interest rate
     * @param type Option type (Call or Put)
     * @param params Solver parameters
     * @return Implied volatility
     */
    double compute_implied_vol(double target_price, 
                               double S, double K, double T, double r, 
                               pricing::OptionType type,
                               const IVSolverParams& params = IVSolverParams{}) noexcept;

} // namespace quant::volatility
