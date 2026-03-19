#pragma once

namespace quant::math {

    constexpr double PI = 3.14159265358979323846;
    constexpr double ONE_OVER_SQRT_2PI = 0.398942280401432677939946;

    /**
     * @brief Computes the Standard Normal Probability Density Function (PDF).
     * @param x The input value.
     * @return The PDF value at x.
     */
    double norm_pdf(double x) noexcept;

    /**
     * @brief Computes the Standard Normal Cumulative Distribution Function (CDF).
     * Uses Abramowitz and Stegun fast approximation.
     * @param x The input value.
     * @return The CDF value at x.
     */
    double norm_cdf(double x) noexcept;

} // namespace quant::math
