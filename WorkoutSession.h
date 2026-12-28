#ifndef WORKOUT_SESSION_H
#define WORKOUT_SESSION_H

#include "ClubRecord.h"
#include <string>
#include <vector>

enum class SessionStatus {
    OPEN,
    FULL,
    COMPLETED,
    CANCELLED
};

class WorkoutSession : public ClubRecord {
private:
    std::string title_;
    std::string hallName_;
    std::string dateTime_;
    int trainerId_;
    int maxCapacity_;
    SessionStatus status_;
    std::vector<int> enrolledClientIds_;

public:
    WorkoutSession(int id, const std::string& title, const std::string& hallName,
                   const std::string& dateTime, int trainerId, int maxCapacity);
    ~WorkoutSession() override = default;

    const std::string& getTitle() const;
    const std::string& getHallName() const;
    const std::string& getDateTime() const;
    int getTrainerId() const;
    int getMaxCapacity() const;
    SessionStatus getStatus() const;
    std::string getStatusText() const;
    const std::vector<int>& getEnrolledClientIds() const;
    int getFreeSlots() const;

    void enrollClient(int clientId);
    void completeSession();
    void cancelSession();

    std::string getCategory() const override;
    std::string formatBrief() const override;
};

#endif
