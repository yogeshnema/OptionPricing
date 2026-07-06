#include "Vanilla.h"
#include <print>

int main() {
    VanillaOption callOption(80, 80, 0.04, 0.3, 1, OptionType::Call);
    VanillaOption putOption(80, 80, 0.04, 0.3, 1, OptionType::Put);
    std::println("Call Option Price: {}", callOption.blackScholesPrice());
    std::println("Put Option Price: {}", putOption.blackScholesPrice());
    return 0;
}