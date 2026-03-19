#include "math/statistics.h"
#include <cmath>

namespace quant::math {

    double norm_pdf(double x) noexcept {
        return ONE_OVER_SQRT_2PI * std::exp(-0.5 * x * x);
    }

    double norm_cdf(double x) noexcept {
        // Fast approximation by Abramowitz and Stegun
        // Max error < 7.5e-8
        bool neg = (x < 0.0);
        if (neg) x = -x;

        double t = 1.0 / (1.0 + 0.2316419 * x);
        double d = norm_pdf(x);

        double poly = t * (0.319381530 + 
                      t * (-0.356563782 + 
                      t * (1.781477937 + 
                      t * (-1.821255978 + 
                      t * 1.330274429))));
        
        double prob = 1.0 - d * poly;
        
        return neg ? (1.0 - prob) : prob;
    }

} // namespace quant::math
