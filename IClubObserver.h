#ifndef ICLUB_OBSERVER_H
#define ICLUB_OBSERVER_H

#include <string>

class IClubObserver {
public:
    virtual ~IClubObserver() = default;
    virtual void onClubEvent(const std::string& category, const std::string& details) = 0;
};

#endif
