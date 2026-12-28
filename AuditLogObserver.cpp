#include "AuditLogObserver.h"
#include <ctime>
#include <iomanip>
#include <sstream>

std::string AuditLogObserver::currentTimeText() {
    std::time_t now = std::time(nullptr);
    std::tm tmBuf{};
    localtime_s(&tmBuf, &now);
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << tmBuf.tm_hour << ":"
        << std::setw(2) << tmBuf.tm_min << ":"
        << std::setw(2) << tmBuf.tm_sec;
    return oss.str();
}

void AuditLogObserver::onClubEvent(const std::string& category, const std::string& details) {
    entries_.push_back({currentTimeText(), category, details});
}

const std::vector<AuditEntry>& AuditLogObserver::getEntries() const {
    return entries_;
}
