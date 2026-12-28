#ifndef AUDIT_LOG_OBSERVER_H
#define AUDIT_LOG_OBSERVER_H

#include "IClubObserver.h"
#include <string>
#include <vector>

struct AuditEntry {
    std::string timestamp;
    std::string category;
    std::string details;
};

class AuditLogObserver : public IClubObserver {
private:
    std::vector<AuditEntry> entries_;

    static std::string currentTimeText();

public:
    void onClubEvent(const std::string& category, const std::string& details) override;
    const std::vector<AuditEntry>& getEntries() const;
};

#endif
