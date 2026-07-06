#include "Vanilla.h"

// Constructor
VanillaOption::VanillaOption(double S, double K, double r, double sigma, double T, OptionType type)
    : spotPrice(S), strikePrice(K), riskFreeRate(r), volatility(sigma), timeToMaturity(T), optionType(type) {
}
// Normal CDF (Gaussian Distribution) - Removed constexpr
[[nodiscard]] double VanillaOption::normalCDF(double x) const {
    return 0.5 * std::erfc(-x * std::sqrt(0.5));
}
// Getter Implementations
[[nodiscard]] double VanillaOption::getStrikePrice() const noexcept { return strikePrice; }
[[nodiscard]] double VanillaOption::getSpotPrice() const noexcept { return spotPrice; }
[[nodiscard]] double VanillaOption::getRiskFreeRate() const noexcept { return riskFreeRate; }
[[nodiscard]] double VanillaOption::getVolatility() const noexcept { return volatility; }
[[nodiscard]] double VanillaOption::getTimeToMaturity() const noexcept { return timeToMaturity; }
[[nodiscard]] OptionType VanillaOption::getOptionType() const noexcept { return optionType; }

[[nodiscard]] std::expected<void, std::string> VanillaOption::setStrikePrice(double K) {
    if (K > 0) {
        strikePrice = K;
        return {};
    }
    return std::unexpected("Invalid strike price: Must be positive.");
}

[[nodiscard]] std::expected<void, std::string> VanillaOption::setSpotPrice(double S) {
    if (S > 0) {
        spotPrice = S;
        return {};
    }
    return std::unexpected("Invalid spot price: Must be positive.");
}

[[nodiscard]] std::expected<void, std::string> VanillaOption::setRiskFreeRate(double r) {
    if (r >= 0) {
        riskFreeRate = r;
        return {};
    }
    return std::unexpected("Invalid risk-free rate: Cannot be negative.");
}

[[nodiscard]] std::expected<void, std::string> VanillaOption::setVolatility(double sigma) {
    if (sigma > 0) {
        volatility = sigma;
        return {};
    }
    return std::unexpected("Invalid volatility: Must be positive.");
}

[[nodiscard]] std::expected<void, std::string> VanillaOption::setTimeToMaturity(double T) {
    if (T >= 0) {
        timeToMaturity = T;
        return {};
    }
    return std::unexpected("Invalid time to maturity: Cannot be negative.");
}
// Black-Scholes Formula Implementation
[[nodiscard]] double VanillaOption::blackScholesPrice() const {
    if (timeToMaturity == 0) {
        return std::max(0.0, (optionType == OptionType::Call)
            ? (spotPrice - strikePrice)
            : (strikePrice - spotPrice));
    }
    // Compute d1 and d2 for Black-Scholes formula
    double sqrtT = std::sqrt(timeToMaturity);
    double d1 = (std::log(spotPrice / strikePrice) +
        (riskFreeRate + 0.5 * volatility * volatility) * timeToMaturity) /
        (volatility * sqrtT);
    double d2 = d1 - volatility * sqrtT;
    // Compute Black-Scholes price using normal CDF
    if (optionType == OptionType::Call) {
        return spotPrice * normalCDF(d1) -
            strikePrice * std::exp(-riskFreeRate * timeToMaturity) * normalCDF(d2);
    }
    else {  // Put Option
        return strikePrice * std::exp(-riskFreeRate * timeToMaturity) * normalCDF(-d2) -
            spotPrice * normalCDF(-d1);
    }
}