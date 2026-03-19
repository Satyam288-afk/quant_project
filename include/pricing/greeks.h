#pragma once
#include "pricing/black_scholes.h"

namespace quant::pricing {

    struct Greeks {
        double delta;
        double gamma;
        double vega;
        double theta;
        double rho;
    };

    /**
     * @brief Computes analytical Greeks for European options.
     * 
     * @param S Spot price
     * @param K Strike price
     * @param T Time to maturity (in years)
     * @param r Risk-free interest rate
     * @param sigma Volatility
     * @param type Option type (Call or Put)
     * @return Greeks struct
     */
    Greeks compute_greeks(double S, double K, double T, double r, double sigma, OptionType type) noexcept;

} // namespace quant::pricing
