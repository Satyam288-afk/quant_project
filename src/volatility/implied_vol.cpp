#include "volatility/implied_vol.h"
#include "pricing/greeks.h"
#include <cmath>
#include <algorithm>

namespace quant::volatility {

    double compute_implied_vol(double target_price, 
                               double S, double K, double T, double r, 
                               pricing::OptionType type,
                               const IVSolverParams& params) noexcept {
        
        if (T <= 0.0) return 0.0;
        
        // Ensure price is above intrinsic value
        double intrinsic = 0.0;
        double discount_K = K * std::exp(-r * T);
        if (type == pricing::OptionType::Call) {
            intrinsic = std::max(0.0, S - discount_K);
        } else {
            intrinsic = std::max(0.0, discount_K - S);
        }
        
        if (target_price <= intrinsic) {
            return params.min_vol;
        }

        double sigma = 0.2; // Initial guess

        for (int i = 0; i < params.max_iterations; ++i) {
            double price = pricing::black_scholes_price(S, K, T, r, sigma, type);
            double diff = price - target_price;

            if (std::abs(diff) < params.tolerance) {
                return sigma;
            }

            pricing::Greeks g = pricing::compute_greeks(S, K, T, r, sigma, type);
            double vega = g.vega;

            if (vega < 1e-6) {
                break; // Fallback to bisection
            }

            double sigma_next = sigma - diff / vega;

            if (sigma_next < params.min_vol || sigma_next > params.max_vol || std::isnan(sigma_next)) {
                break; // Fallback to bisection
            }

            sigma = sigma_next;
        }

        // Bisection fallback
        double low = params.min_vol;
        double high = params.max_vol;
        sigma = 0.5 * (low + high);

        for (int i = 0; i < params.max_iterations; ++i) {
            double price = pricing::black_scholes_price(S, K, T, r, sigma, type);
            double diff = price - target_price;

            if (std::abs(diff) < params.tolerance) {
                return sigma;
            }

            if (diff > 0.0) {
                high = sigma;
            } else {
                low = sigma;
            }

            sigma = 0.5 * (low + high);
        }

        return sigma; // Best effort
    }

} // namespace quant::volatility
