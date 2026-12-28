#ifndef MEMBERSHIP_FACTORY_H
#define MEMBERSHIP_FACTORY_H

#include "Membership.h"
#include <memory>
#include <string>

class MembershipFactory {
public:
    static std::shared_ptr<Membership> createMembership(MembershipTier tier, int id,
                                                        const std::string& customTitle = "");
};

#endif
