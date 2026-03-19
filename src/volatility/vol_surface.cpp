#include "volatility/vol_surface.h"
#include <algorithm>
#include <stdexcept>
#include <iterator>

namespace quant::volatility {

    VolatilitySurface::VolatilitySurface(std::vector<double> strikes, 
                                         std::vector<double> maturities, 
                                         std::vector<std::vector<double>> vol_grid)
        : strikes_(std::move(strikes)), maturities_(std::move(maturities)), vol_grid_(std::move(vol_grid)) {
        
        if (strikes_.empty() || maturities_.empty()) {
            throw std::invalid_argument("Strikes and maturities cannot be empty.");
        }
        if (vol_grid_.size() != maturities_.size()) {
            throw std::invalid_argument("Volatility grid maturity dimension mismatch.");
        }
        for (const auto& row : vol_grid_) {
            if (row.size() != strikes_.size()) {
                throw std::invalid_argument("Volatility grid strike dimension mismatch.");
            }
        }
    }

    double VolatilitySurface::get_vol_for(double K, double T) const noexcept {
        auto upper_K_it = std::lower_bound(strikes_.begin(), strikes_.end(), K);
        auto upper_T_it = std::lower_bound(maturities_.begin(), maturities_.end(), T);

        if (upper_K_it == strikes_.end()) --upper_K_it;
        if (upper_T_it == maturities_.end()) --upper_T_it;
        
        auto lower_K_it = upper_K_it;
        if (lower_K_it != strikes_.begin() && *lower_K_it > K) --lower_K_it;

        auto lower_T_it = upper_T_it;
        if (lower_T_it != maturities_.begin() && *lower_T_it > T) --lower_T_it;

        size_t k1 = std::distance(strikes_.begin(), lower_K_it);
        size_t k2 = std::distance(strikes_.begin(), upper_K_it);
        size_t t1 = std::distance(maturities_.begin(), lower_T_it);
        size_t t2 = std::distance(maturities_.begin(), upper_T_it);

        double K1 = strikes_[k1];
        double K2 = strikes_[k2];
        double T1 = maturities_[t1];
        double T2 = maturities_[t2];

        double vol_T1_K1 = vol_grid_[t1][k1];
        double vol_T1_K2 = vol_grid_[t1][k2];
        double vol_T2_K1 = vol_grid_[t2][k1];
        double vol_T2_K2 = vol_grid_[t2][k2];

        double K_fraction = (K2 == K1) ? 0.0 : (K - K1) / (K2 - K1);
        K_fraction = std::clamp(K_fraction, 0.0, 1.0);

        double T_fraction = (T2 == T1) ? 0.0 : (T - T1) / (T2 - T1);
        T_fraction = std::clamp(T_fraction, 0.0, 1.0);

        double vol_T1_interp = vol_T1_K1 + K_fraction * (vol_T1_K2 - vol_T1_K1);
        double vol_T2_interp = vol_T2_K1 + K_fraction * (vol_T2_K2 - vol_T2_K1);

        return vol_T1_interp + T_fraction * (vol_T2_interp - vol_T1_interp);
    }

} // namespace quant::volatility
