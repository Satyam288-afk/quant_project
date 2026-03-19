#include "engine/options_engine.h"
#include <iostream>
#include <iomanip>

using namespace quant::engine;
using namespace quant::pricing;

void print_output(const OptionInput& in, const OutputPricing& out) {
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "=== Option Pricing Result ===\n";
    std::cout << "Parameters:\n";
    std::cout << "  Type: " << (in.type == OptionType::Call ? "Call" : "Put") << "\n";
    std::cout << "  Spot (S): " << in.S << "\n";
    std::cout << "  Strike (K): " << in.K << "\n";
    std::cout << "  Time (T): " << in.T << " years\n";
    std::cout << "  Risk-Free Rate (r): " << in.r * 100 << "%\n";
    std::cout << "  Volatility (sigma): " << in.sigma * 100 << "%\n";
    std::cout << "-----------------------------\n";
    std::cout << "Price: " << out.price << "\n";
    std::cout << "Greeks:\n";
    std::cout << "  Delta: " << out.greeks.delta << "\n";
    std::cout << "  Gamma: " << out.greeks.gamma << "\n";
    std::cout << "  Vega:  " << out.greeks.vega << "\n";
    std::cout << "  Theta: " << out.greeks.theta << "\n";
    std::cout << "  Rho:   " << out.greeks.rho << "\n";
    std::cout << "=============================\n\n";
}

int main() {
    OptionsEngine engine;

    OptionInput call_option = {100.0, 100.0, 1.0, 0.05, 0.2, OptionType::Call};
    OutputPricing call_out = engine.price_and_greeks(call_option);
    print_output(call_option, call_out);

    OptionInput put_option = {100.0, 100.0, 1.0, 0.05, 0.2, OptionType::Put};
    OutputPricing put_out = engine.price_and_greeks(put_option);
    print_output(put_option, put_out);

    return 0;
}
