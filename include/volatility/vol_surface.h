#pragma once
#include <vector>

namespace quant::volatility {

    class VolatilitySurface {
    public:
        /**
         * @brief Initialize with a grid of strikes and maturities.
         * Assumes strikes and maturities are sorted in ascending order.
         */
        VolatilitySurface(std::vector<double> strikes, 
                          std::vector<double> maturities, 
                          std::vector<std::vector<double>> vol_grid);

        /**
         * @brief Computes bilinear interpolation of volatility for given strike and maturity.
         */
        double get_vol_for(double K, double T) const noexcept;

    private:
        std::vector<double> strikes_;
        std::vector<double> maturities_;
        std::vector<std::vector<double>> vol_grid_; // [maturity_idx][strike_idx]
    };

} // namespace quant::volatility
