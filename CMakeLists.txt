cmake_minimum_required(VERSION 3.16)
project(FitnessClub LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(fitclub
    main.cpp
    ClubRecord.cpp
    ClubMember.cpp
    Membership.cpp
    StandardMembership.cpp
    VipMembership.cpp
    Client.cpp
    Trainer.cpp
    WorkoutSession.cpp
    MembershipFactory.cpp
    PricingStrategies.cpp
    AuditLogObserver.cpp
    ClubDatabase.cpp
    ColorTerminalView.cpp
    PlainTextView.cpp
    FitnessClubApp.cpp
)
