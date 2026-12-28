@echo off
g++ -std=c++17 -Wall -Wextra -O2 main.cpp ClubRecord.cpp ClubMember.cpp Membership.cpp StandardMembership.cpp VipMembership.cpp Client.cpp Trainer.cpp WorkoutSession.cpp MembershipFactory.cpp PricingStrategies.cpp AuditLogObserver.cpp ClubDatabase.cpp ColorTerminalView.cpp PlainTextView.cpp FitnessClubApp.cpp -o fitclub.exe
if %ERRORLEVEL% NEQ 0 exit /b %ERRORLEVEL%
echo Build succeeded: fitclub.exe
