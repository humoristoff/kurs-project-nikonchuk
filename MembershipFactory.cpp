#include "MembershipFactory.h"
#include "StandardMembership.h"
#include "VipMembership.h"

std::shared_ptr<Membership> MembershipFactory::createMembership(MembershipTier tier, int id,
                                                                const std::string& customTitle) {
    if (tier == MembershipTier::VIP) {
        std::string title = customTitle.empty() ? "VIP Все включено (30 дн.)" : customTitle;
        return std::make_shared<VipMembership>(id, title, 180.0, 30, 15.0);
    }
    std::string title = customTitle.empty() ? "Базовый 12 посещений (30 дн.)" : customTitle;
    return std::make_shared<StandardMembership>(id, title, 95.0, 30, 12);
}
