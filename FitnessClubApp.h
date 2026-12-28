#ifndef FITNESS_CLUB_APP_H
#define FITNESS_CLUB_APP_H

#include "ClubDatabase.h"
#include "IClubView.h"
#include "IPricingStrategy.h"
#include "AuditLogObserver.h"
#include <memory>
#include <string>

class FitnessClubApp {
private:
    ClubDatabase db_;
    AuditLogObserver auditLog_;
    std::unique_ptr<IClubView> view_;
    std::unique_ptr<IPricingStrategy> pricing_;

    int readIntInRange(const std::string& prompt, int minVal, int maxVal);
    std::string readTextLine(const std::string& prompt);
    void pauseScreen();

    void handleAddMemberDialog();
    void handleMembershipDialog();
    void handleSessionDialog();
    void handlePricingSwitchDialog();

public:
    explicit FitnessClubApp(std::unique_ptr<IClubView> view);
    void setPricingMode(PricingMode mode);
    void run();
};

#endif
