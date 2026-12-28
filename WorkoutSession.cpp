#include "WorkoutSession.h"
#include "ClubExceptions.h"
#include <algorithm>
#include <sstream>

WorkoutSession::WorkoutSession(int id, const std::string& title, const std::string& hallName,
                               const std::string& dateTime, int trainerId, int maxCapacity)
    : ClubRecord(id),
      title_(title),
      hallName_(hallName),
      dateTime_(dateTime),
      trainerId_(trainerId),
      maxCapacity_(maxCapacity),
      status_(SessionStatus::OPEN) {
    if (title_.empty()) {
        throw ValidationException("Название занятия не может быть пустым!");
    }
    if (maxCapacity_ < 1 || maxCapacity_ > 40) {
        throw ValidationException("Вместимость занятия должна быть от 1 до 40 человек!");
    }
}

const std::string& WorkoutSession::getTitle() const {
    return title_;
}

const std::string& WorkoutSession::getHallName() const {
    return hallName_;
}

const std::string& WorkoutSession::getDateTime() const {
    return dateTime_;
}

int WorkoutSession::getTrainerId() const {
    return trainerId_;
}

int WorkoutSession::getMaxCapacity() const {
    return maxCapacity_;
}

SessionStatus WorkoutSession::getStatus() const {
    return status_;
}

std::string WorkoutSession::getStatusText() const {
    switch (status_) {
        case SessionStatus::OPEN: return "Открыто";
        case SessionStatus::FULL: return "Заполнено";
        case SessionStatus::COMPLETED: return "Проведено";
        case SessionStatus::CANCELLED: return "Отменено";
    }
    return "Открыто";
}

const std::vector<int>& WorkoutSession::getEnrolledClientIds() const {
    return enrolledClientIds_;
}

int WorkoutSession::getFreeSlots() const {
    return maxCapacity_ - static_cast<int>(enrolledClientIds_.size());
}

void WorkoutSession::enrollClient(int clientId) {
    if (status_ == SessionStatus::COMPLETED) {
        throw BookingConflictException("Занятие уже проведено, запись закрыта!");
    }
    if (status_ == SessionStatus::CANCELLED) {
        throw BookingConflictException("Занятие отменено, запись невозможна!");
    }
    if (std::find(enrolledClientIds_.begin(), enrolledClientIds_.end(), clientId) != enrolledClientIds_.end()) {
        throw BookingConflictException("Клиент уже записан на данное занятие!");
    }
    if (static_cast<int>(enrolledClientIds_.size()) >= maxCapacity_) {
        throw BookingConflictException("Свободных мест на занятии нет!");
    }
    enrolledClientIds_.push_back(clientId);
    if (static_cast<int>(enrolledClientIds_.size()) >= maxCapacity_) {
        status_ = SessionStatus::FULL;
    }
}

void WorkoutSession::completeSession() {
    if (status_ == SessionStatus::COMPLETED) {
        throw BookingConflictException("Занятие уже отмечено как проведённое!");
    }
    if (status_ == SessionStatus::CANCELLED) {
        throw BookingConflictException("Отменённое занятие нельзя завершить!");
    }
    status_ = SessionStatus::COMPLETED;
}

void WorkoutSession::cancelSession() {
    if (status_ == SessionStatus::COMPLETED) {
        throw BookingConflictException("Нельзя отменить уже проведённое занятие!");
    }
    status_ = SessionStatus::CANCELLED;
}

std::string WorkoutSession::getCategory() const {
    return "WorkoutSession";
}

std::string WorkoutSession::formatBrief() const {
    std::ostringstream oss;
    oss << "#" << id_ << " " << title_ << " (" << dateTime_ << ", " << hallName_ << ")";
    return oss.str();
}
