#include "Trainer.h"
#include "ClubExceptions.h"
#include <algorithm>
#include <sstream>

Trainer::Trainer(int id, const std::string& fullName, const std::string& phone, int birthYear,
                 const std::string& specialization, const std::string& qualification,
                 double hourlyRate, int sessionsLed, double rating)
    : ClubMember(id, fullName, phone, birthYear),
      specialization_(specialization),
      qualification_(qualification),
      hourlyRate_(hourlyRate),
      sessionsLed_(sessionsLed),
      rating_(rating) {
    if (hourlyRate_ <= 0.0) {
        throw ValidationException("Ставка тренера должна быть положительным числом!");
    }
}

const std::string& Trainer::getSpecialization() const {
    return specialization_;
}

const std::string& Trainer::getQualification() const {
    return qualification_;
}

double Trainer::getHourlyRate() const {
    return hourlyRate_;
}

int Trainer::getSessionsLed() const {
    return sessionsLed_;
}

double Trainer::getRating() const {
    return rating_;
}

void Trainer::recordCompletedSession() {
    ++sessionsLed_;
    rating_ = std::min(5.0, rating_ + 0.02);
}

std::string Trainer::getCategory() const {
    return "Trainer";
}

std::string Trainer::formatBrief() const {
    std::ostringstream oss;
    oss << "#" << id_ << " " << fullName_ << " [" << specialization_ << "]";
    return oss.str();
}

std::string Trainer::getRoleTitle() const {
    return "Тренер";
}

double Trainer::getActivityScore() const {
    double score = rating_ * 1.6 + std::min(2.0, sessionsLed_ * 0.05);
    return std::min(10.0, std::max(1.0, score));
}
