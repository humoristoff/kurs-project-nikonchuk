#ifndef PRICING_STRATEGIES_H
#define PRICING_STRATEGIES_H

#include "IPricingStrategy.h"
#include <memory>

class RegularPricingStrategy : public IPricingStrategy {
public:
    std::string getPolicyName() const override;
    double computeFinalPrice(const Membership& membership, int loyaltyPoints) const override;
};

class LoyaltyDiscountStrategy : public IPricingStrategy {
public:
    std::string getPolicyName() const override;
    double computeFinalPrice(const Membership& membership, int loyaltyPoints) const override;
};

std::unique_ptr<IPricingStrategy> makePricingStrategy(PricingMode mode);

#endif
