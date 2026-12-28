#ifndef MEMBERSHIP_H
#define MEMBERSHIP_H

#include <string>

enum class MembershipTier {
    STANDARD = 1,
    VIP = 2
};

class Membership {
protected:
    int id_;
    std::string title_;
    double basePrice_;
    int durationDays_;
    int remainingVisits_;

public:
    Membership(int id, const std::string& title, double basePrice, int durationDays, int visits);
    virtual ~Membership() = default;

    int getId() const;
    const std::string& getTitle() const;
    double getBasePrice() const;
    int getDurationDays() const;
    int getRemainingVisits() const;

    virtual std::string getTierName() const = 0;
    virtual double calculateMonthlyCost() const = 0;
    virtual bool hasSpaAccess() const = 0;
    virtual bool isUnlimited() const = 0;
    virtual void consumeVisit() = 0;
};

#endif
