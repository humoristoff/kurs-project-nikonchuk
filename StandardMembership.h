#ifndef STANDARD_MEMBERSHIP_H
#define STANDARD_MEMBERSHIP_H

#include "Membership.h"

class StandardMembership : public Membership {
public:
    StandardMembership(int id, const std::string& title, double basePrice, int durationDays, int visits);
    ~StandardMembership() override = default;

    std::string getTierName() const override;
    double calculateMonthlyCost() const override;
    bool hasSpaAccess() const override;
    bool isUnlimited() const override;
    void consumeVisit() override;
};

#endif
