#pragma once

namespace quant::pricing {

    enum class OptionType {
        Call,
        Put
    };

    /**
     * @brief Computes the Black-Scholes price for a European option.
     * 
     * @param S Spot price
     * @param K Strike price
     * @param T Time to maturity (in years)
     * @param r Risk-free interest rate
     * @param sigma Volatility
     * @param type Option type (Call or Put)
     * @return Option price
     */
    double black_scholes_price(double S, double K, double T, double r, double sigma, OptionType type) noexcept;

} // namespace quant::pricing
