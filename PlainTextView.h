#ifndef PLAIN_TEXT_VIEW_H
#define PLAIN_TEXT_VIEW_H

#include "IClubView.h"

class PlainTextView : public IClubView {
public:
    PlainTextView() = default;
    ~PlainTextView() override = default;

    void clear() override;
    void drawBanner(const std::string& title) override;
    void drawMainMenu(const std::string& pricingPolicyName) override;
    void drawClients(const std::vector<const Client*>& clients,
                     const IPricingStrategy& pricing) override;
    void drawTrainers(const std::map<int, Trainer>& trainers) override;
    void drawSchedule(const std::map<int, WorkoutSession>& sessions,
                      const ClubDatabase& db) override;
    void drawAnalytics(const ClubSummary& summary,
                       const std::set<std::string>& halls,
                       const std::string& pricingPolicyName) override;
    void drawAuditLog(const std::vector<AuditEntry>& entries) override;
    void showNotice(const std::string& text) override;
    void showError(const std::string& text) override;
};

#endif
