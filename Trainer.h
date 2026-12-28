#ifndef TRAINER_H
#define TRAINER_H

#include "ClubMember.h"
#include <string>

class Trainer : public ClubMember {
private:
    std::string specialization_;
    std::string qualification_;
    double hourlyRate_;
    int sessionsLed_;
    double rating_;

public:
    Trainer(int id, const std::string& fullName, const std::string& phone, int birthYear,
            const std::string& specialization, const std::string& qualification,
            double hourlyRate, int sessionsLed = 0, double rating = 4.8);
    ~Trainer() override = default;

    const std::string& getSpecialization() const;
    const std::string& getQualification() const;
    double getHourlyRate() const;
    int getSessionsLed() const;
    double getRating() const;

    void recordCompletedSession();

    std::string getCategory() const override;
    std::string formatBrief() const override;
    std::string getRoleTitle() const override;
    double getActivityScore() const override;
};

#endif
