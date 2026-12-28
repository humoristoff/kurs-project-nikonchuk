#ifndef CLUB_MEMBER_H
#define CLUB_MEMBER_H

#include "ClubRecord.h"
#include <string>

class ClubMember : public ClubRecord {
protected:
    std::string fullName_;
    std::string phone_;
    int birthYear_;

public:
    ClubMember(int id, const std::string& fullName, const std::string& phone, int birthYear);
    ~ClubMember() override = default;

    const std::string& getFullName() const;
    const std::string& getPhone() const;
    int getBirthYear() const;
    int getAge(int currentYear = 2026) const;

    virtual std::string getRoleTitle() const = 0;
    virtual double getActivityScore() const = 0;
};

#endif
