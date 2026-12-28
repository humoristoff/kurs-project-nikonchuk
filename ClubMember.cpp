#include "ClubMember.h"
#include "ClubExceptions.h"

ClubMember::ClubMember(int id, const std::string& fullName, const std::string& phone, int birthYear)
    : ClubRecord(id), fullName_(fullName), phone_(phone), birthYear_(birthYear) {
    if (fullName_.empty()) {
        throw ValidationException("ФИО участника клуба не может быть пустым!");
    }
    if (birthYear_ < 1940 || birthYear_ > 2012) {
        throw ValidationException("Год рождения должен быть в диапазоне 1940-2012!", std::to_string(birthYear_));
    }
}

const std::string& ClubMember::getFullName() const {
    return fullName_;
}

const std::string& ClubMember::getPhone() const {
    return phone_;
}

int ClubMember::getBirthYear() const {
    return birthYear_;
}

int ClubMember::getAge(int currentYear) const {
    return currentYear - birthYear_;
}
