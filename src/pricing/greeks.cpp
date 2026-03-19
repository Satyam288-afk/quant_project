#include "pricing/greeks.h"
#include "math/statistics.h"
#include <cmath>

namespace quant::pricing {

    Greeks compute_greeks(double S, double K, double T, double r, double sigma, OptionType type) noexcept {
        Greeks g{0.0, 0.0, 0.0, 0.0, 0.0};

        if (T <= 0.0 || sigma <= 0.0) {
            // Options are expired or have zero volatility
            // Returning zeros for simplicity - in reality Delta might be 1 or 0 depending on moneyness
            if (T <= 0.0) {
                if (type == OptionType::Call) {
                    g.delta = (S > K) ? 1.0 : 0.0;
                } else {
                    g.delta = (S < K) ? -1.0 : 0.0;
                }
            }
            return g;
        }

        double sqrt_T = std::sqrt(T);
        double d1 = (std::log(S / K) + (r + 0.5 * sigma * sigma) * T) / (sigma * sqrt_T);
        double d2 = d1 - sigma * sqrt_T;

        double pdf_d1 = math::norm_pdf(d1);
        double cdf_d1 = math::norm_cdf(d1);

        // Gamma and Vega are the same for Calls and Puts
        g.gamma = pdf_d1 / (S * sigma * sqrt_T);
        g.vega  = S * pdf_d1 * sqrt_T;

        double exp_rt = std::exp(-r * T);

        if (type == OptionType::Call) {
            g.delta = cdf_d1;
            g.theta = -(S * pdf_d1 * sigma) / (2.0 * sqrt_T) - r * K * exp_rt * math::norm_cdf(d2);
            g.rho   = K * T * exp_rt * math::norm_cdf(d2);
        } else {
            g.delta = cdf_d1 - 1.0;
            g.theta = -(S * pdf_d1 * sigma) / (2.0 * sqrt_T) + r * K * exp_rt * math::norm_cdf(-d2);
            g.rho   = -K * T * exp_rt * math::norm_cdf(-d2);
        }

        return g;
    }

} // namespace quant::pricing
