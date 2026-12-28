#include "PricingStrategies.h"
#include <algorithm>

std::string RegularPricingStrategy::getPolicyName() const {
    return "Базовый прайс (без скидок)";
}

double RegularPricingStrategy::computeFinalPrice(const Membership& membership, int) const {
    return membership.calculateMonthlyCost();
}

std::string LoyaltyDiscountStrategy::getPolicyName() const {
    return "Клубная лояльность (до -20%)";
}

double LoyaltyDiscountStrategy::computeFinalPrice(const Membership& membership, int loyaltyPoints) const {
    double base = membership.calculateMonthlyCost();
    double discountPercent = std::min(20.0, (loyaltyPoints / 50) * 5.0);
    return base * (1.0 - discountPercent / 100.0);
}

std::unique_ptr<IPricingStrategy> makePricingStrategy(PricingMode mode) {
    if (mode == PricingMode::LOYALTY) {
        return std::make_unique<LoyaltyDiscountStrategy>();
    }
    return std::make_unique<RegularPricingStrategy>();
}
