#ifndef COLOR_TERMINAL_VIEW_H
#define COLOR_TERMINAL_VIEW_H

#include "IClubView.h"
#include <windows.h>

class ColorTerminalView : public IClubView {
private:
    HANDLE handle_;

    void applyColor(WORD color);
    void restoreColor();
    static size_t utf8Length(const std::string& s);
    static std::string padCell(const std::string& s, size_t width);
    static std::string makeLine(const std::string& unit, size_t count);
    void drawFilledBar(const std::string& text, size_t width, WORD color);
    void drawTwoColRow(const std::string& leftKey, const std::string& leftLabel,
                       const std::string& rightKey, const std::string& rightLabel,
                       size_t colW);

public:
    ColorTerminalView();
    ~ColorTerminalView() override = default;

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
