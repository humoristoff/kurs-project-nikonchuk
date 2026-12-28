#include "Client.h"
#include "ClubExceptions.h"
#include <algorithm>
#include <sstream>

Client::Client(int id, const std::string& fullName, const std::string& phone, int birthYear,
               const std::string& fitnessGoal, std::shared_ptr<Membership> membership)
    : ClubMember(id, fullName, phone, birthYear),
      fitnessGoal_(fitnessGoal),
      membership_(std::move(membership)),
      visitsCompleted_(0),
      loyaltyPoints_(0) {}

const std::string& Client::getFitnessGoal() const {
    return fitnessGoal_;
}

std::shared_ptr<Membership> Client::getMembership() const {
    return membership_;
}

void Client::assignMembership(std::shared_ptr<Membership> membership) {
    membership_ = std::move(membership);
}

int Client::getVisitsCompleted() const {
    return visitsCompleted_;
}

int Client::getLoyaltyPoints() const {
    return loyaltyPoints_;
}

void Client::registerVisit() {
    if (!membership_) {
        throw BookingConflictException("У клиента отсутствует активный абонемент!");
    }
    membership_->consumeVisit();
    ++visitsCompleted_;
    loyaltyPoints_ += membership_->hasSpaAccess() ? 25 : 15;
}

std::string Client::getCategory() const {
    return "Client";
}

std::string Client::formatBrief() const {
    std::ostringstream oss;
    oss << "#" << id_ << " " << fullName_ << " (" << fitnessGoal_ << ")";
    return oss.str();
}

std::string Client::getRoleTitle() const {
    return "Клиент";
}

double Client::getActivityScore() const {
    double score = 5.0 + visitsCompleted_ * 0.35 + (loyaltyPoints_ / 200.0);
    return std::min(10.0, std::max(1.0, score));
}
