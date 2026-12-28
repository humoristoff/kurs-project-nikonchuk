#ifndef IPRICING_STRATEGY_H
#define IPRICING_STRATEGY_H

#include "Membership.h"
#include <string>

enum class PricingMode {
    REGULAR = 1,
    LOYALTY = 2
};

class IPricingStrategy {
public:
    virtual ~IPricingStrategy() = default;
    virtual std::string getPolicyName() const = 0;
    virtual double computeFinalPrice(const Membership& membership, int loyaltyPoints) const = 0;
};

#endif
