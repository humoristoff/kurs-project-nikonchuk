#include "VipMembership.h"

VipMembership::VipMembership(int id, const std::string& title, double basePrice,
                             int durationDays, double ptDiscount)
    : StandardMembership(id, title, basePrice, durationDays, -1),
      personalTrainingDiscount_(ptDiscount) {}

double VipMembership::getPersonalTrainingDiscount() const {
    return personalTrainingDiscount_;
}

std::string VipMembership::getTierName() const {
    return "VIP Безлимит";
}

double VipMembership::calculateMonthlyCost() const {
    return StandardMembership::calculateMonthlyCost() * 1.15;
}

bool VipMembership::hasSpaAccess() const {
    return true;
}

bool VipMembership::isUnlimited() const {
    return true;
}

void VipMembership::consumeVisit() {
}
