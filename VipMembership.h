#ifndef VIP_MEMBERSHIP_H
#define VIP_MEMBERSHIP_H

#include "StandardMembership.h"

class VipMembership : public StandardMembership {
private:
    double personalTrainingDiscount_;

public:
    VipMembership(int id, const std::string& title, double basePrice, int durationDays,
                  double ptDiscount = 15.0);
    ~VipMembership() override = default;

    double getPersonalTrainingDiscount() const;

    std::string getTierName() const override;
    double calculateMonthlyCost() const override;
    bool hasSpaAccess() const override;
    bool isUnlimited() const override;
    void consumeVisit() override;
};

#endif
