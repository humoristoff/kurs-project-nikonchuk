#include "StandardMembership.h"
#include "ClubExceptions.h"

StandardMembership::StandardMembership(int id, const std::string& title, double basePrice,
                                       int durationDays, int visits)
    : Membership(id, title, basePrice, durationDays, visits) {}

std::string StandardMembership::getTierName() const {
    return "Стандарт";
}

double StandardMembership::calculateMonthlyCost() const {
    double months = static_cast<double>(durationDays_) / 30.0;
    return months > 0.0 ? basePrice_ / months : basePrice_;
}

bool StandardMembership::hasSpaAccess() const {
    return false;
}

bool StandardMembership::isUnlimited() const {
    return false;
}

void StandardMembership::consumeVisit() {
    if (remainingVisits_ <= 0) {
        throw BookingConflictException("На стандартном абонементе не осталось доступных посещений!");
    }
    --remainingVisits_;
}
