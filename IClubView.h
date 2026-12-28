#ifndef ICLUB_VIEW_H
#define ICLUB_VIEW_H

#include "ClubDatabase.h"
#include "IPricingStrategy.h"
#include "AuditLogObserver.h"
#include <string>
#include <vector>

class IClubView {
public:
    virtual ~IClubView() = default;

    virtual void clear() = 0;
    virtual void drawBanner(const std::string& title) = 0;
    virtual void drawMainMenu(const std::string& pricingPolicyName) = 0;
    virtual void drawClients(const std::vector<const Client*>& clients,
                             const IPricingStrategy& pricing) = 0;
    virtual void drawTrainers(const std::map<int, Trainer>& trainers) = 0;
    virtual void drawSchedule(const std::map<int, WorkoutSession>& sessions,
                              const ClubDatabase& db) = 0;
    virtual void drawAnalytics(const ClubSummary& summary,
                               const std::set<std::string>& halls,
                               const std::string& pricingPolicyName) = 0;
    virtual void drawAuditLog(const std::vector<AuditEntry>& entries) = 0;
    virtual void showNotice(const std::string& text) = 0;
    virtual void showError(const std::string& text) = 0;
};

#endif
