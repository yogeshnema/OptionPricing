#pragma once
#include <cmath>
#include <numbers>  // For std::numbers::pi
#include <expected> // C++23: Better error handling
#include <string>
// Enum class for Call/Put options
enum class OptionType { Call, Put };


class VanillaOption {
private:
    double strikePrice{};
    double spotPrice{};
    double riskFreeRate{};
    double volatility{};
    double timeToMaturity{};
    OptionType optionType{};
    [[nodiscard]] double normalCDF(double x) const; 
public:
    // Constructor
    VanillaOption(double S, double K, double r, double sigma, double T, OptionType type);
    // Getters
    [[nodiscard]] double getStrikePrice() const noexcept;
    [[nodiscard]] double getSpotPrice() const noexcept;
    [[nodiscard]] double getRiskFreeRate() const noexcept;
    [[nodiscard]] double getVolatility() const noexcept;
    [[nodiscard]] double getTimeToMaturity() const noexcept;
    [[nodiscard]] OptionType getOptionType() const noexcept;
    // Setters with error handling using `std::expected`
    [[nodiscard]] std::expected<void, std::string> setStrikePrice(double K);
    [[nodiscard]] std::expected<void, std::string> setSpotPrice(double S);
    [[nodiscard]] std::expected<void, std::string> setRiskFreeRate(double r);
    [[nodiscard]] std::expected<void, std::string> setVolatility(double sigma);
    [[nodiscard]] std::expected<void, std::string> setTimeToMaturity(double T);
    // Black-Scholes pricing function
    [[nodiscard]] double blackScholesPrice() const;
};