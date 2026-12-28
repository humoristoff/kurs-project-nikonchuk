#ifndef CLUB_RECORD_H
#define CLUB_RECORD_H

#include <string>

class ClubRecord {
protected:
    int id_;
    std::string createdDate_;

    static std::string currentDateText();

public:
    explicit ClubRecord(int id);
    virtual ~ClubRecord() = default;

    int getId() const;
    const std::string& getCreatedDate() const;

    virtual std::string getCategory() const = 0;
    virtual std::string formatBrief() const = 0;
};

#endif
