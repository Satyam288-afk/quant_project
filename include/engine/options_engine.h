#pragma once
#include "pricing/black_scholes.h"
#include "pricing/greeks.h"
#include "volatility/implied_vol.h"
#include <vector>

namespace quant::engine {

    struct OptionInput {
        double S;
        double K;
        double T;
        double r;
        double sigma;
        pricing::OptionType type;
    };

    struct OutputPricing {
        double price;
        pricing::Greeks greeks;
    };

    class OptionsEngine {
    public:
        OptionsEngine() = default;

        /**
         * @brief Price a single option and compute Greeks
         */
        OutputPricing price_and_greeks(const OptionInput& input) const noexcept;

        /**
         * @brief Batch price multiple options. Supports multi-threading (std::async).
         */
        std::vector<double> batch_price(const std::vector<OptionInput>& inputs, bool parallel = false) const;

        /**
         * @brief Batch compute implied volatility
         */
        std::vector<double> batch_implied_vol(const std::vector<OptionInput>& inputs, 
                                              const std::vector<double>& market_prices,
                                              bool parallel = false) const;
    };

} // namespace quant::engine
