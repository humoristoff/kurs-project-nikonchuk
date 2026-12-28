#ifndef CLIENT_H
#define CLIENT_H

#include "ClubMember.h"
#include "Membership.h"
#include <memory>
#include <string>

class Client : public ClubMember {
private:
    std::string fitnessGoal_;
    std::shared_ptr<Membership> membership_;
    int visitsCompleted_;
    int loyaltyPoints_;

public:
    Client(int id, const std::string& fullName, const std::string& phone, int birthYear,
           const std::string& fitnessGoal, std::shared_ptr<Membership> membership);
    ~Client() override = default;

    const std::string& getFitnessGoal() const;
    std::shared_ptr<Membership> getMembership() const;
    void assignMembership(std::shared_ptr<Membership> membership);
    int getVisitsCompleted() const;
    int getLoyaltyPoints() const;

    void registerVisit();

    std::string getCategory() const override;
    std::string formatBrief() const override;
    std::string getRoleTitle() const override;
    double getActivityScore() const override;
};

#endif
