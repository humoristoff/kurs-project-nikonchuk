#include "Membership.h"
#include "ClubExceptions.h"

Membership::Membership(int id, const std::string& title, double basePrice, int durationDays, int visits)
    : id_(id), title_(title), basePrice_(basePrice), durationDays_(durationDays), remainingVisits_(visits) {
    if (basePrice_ <= 0.0) {
        throw ValidationException("Базовая стоимость абонемента должна быть положительной!");
    }
    if (durationDays_ <= 0) {
        throw ValidationException("Срок действия абонемента должен превышать 0 дней!");
    }
}

int Membership::getId() const {
    return id_;
}

const std::string& Membership::getTitle() const {
    return title_;
}

double Membership::getBasePrice() const {
    return basePrice_;
}

int Membership::getDurationDays() const {
    return durationDays_;
}

int Membership::getRemainingVisits() const {
    return remainingVisits_;
}
