cmake_minimum_required(VERSION 3.15)
project(QuantPricingEngine VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable aggressive optimizations for pricing engine
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-O3 -march=native -ffast-math -Wall -Wextra -Wpedantic)
endif()

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Math library module
add_library(quant_math STATIC
    src/math/statistics.cpp
)

# Pricing Engine module
add_library(quant_pricing STATIC
    src/pricing/black_scholes.cpp
    src/pricing/greeks.cpp
    src/volatility/implied_vol.cpp
    src/volatility/vol_surface.cpp
    src/engine/options_engine.cpp
)
target_link_libraries(quant_pricing PRIVATE quant_math)

# Tests
add_executable(test_pricing tests/test_pricing.cpp)
target_link_libraries(test_pricing PRIVATE quant_pricing)

add_executable(test_volatility tests/test_volatility.cpp)
target_link_libraries(test_volatility PRIVATE quant_pricing)

# Benchmarks
add_executable(run_benchmarks benchmarks/benchmark_engine.cpp)
target_link_libraries(run_benchmarks PRIVATE quant_pricing)

# Executable
add_executable(pricing_app main.cpp)
target_link_libraries(pricing_app PRIVATE quant_pricing)
