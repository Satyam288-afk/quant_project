#include "pricing/black_scholes.h"
#include "math/statistics.h"
#include <cmath>
#include <algorithm>

namespace quant::pricing {

    double black_scholes_price(double S, double K, double T, double r, double sigma, OptionType type) noexcept {
        // Handle edge cases
        if (T <= 0.0) {
            if (type == OptionType::Call) {
                return std::max(0.0, S - K);
            } else {
                return std::max(0.0, K - S);
            }
        }
        if (sigma <= 0.0) {
            double discount_K = K * std::exp(-r * T);
            if (type == OptionType::Call) {
                return std::max(0.0, S - discount_K);
            } else {
                return std::max(0.0, discount_K - S);
            }
        }

        double d1 = (std::log(S / K) + (r + 0.5 * sigma * sigma) * T) / (sigma * std::sqrt(T));
        double d2 = d1 - sigma * std::sqrt(T);

        double discount_K = K * std::exp(-r * T);

        if (type == OptionType::Call) {
            return S * math::norm_cdf(d1) - discount_K * math::norm_cdf(d2);
        } else {
            return discount_K * math::norm_cdf(-d2) - S * math::norm_cdf(-d1);
        }
    }

} // namespace quant::pricing
