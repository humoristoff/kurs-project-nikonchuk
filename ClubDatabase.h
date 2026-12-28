#ifndef CLUB_DATABASE_H
#define CLUB_DATABASE_H

#include "Client.h"
#include "Trainer.h"
#include "WorkoutSession.h"
#include "IClubObserver.h"
#include <map>
#include <set>
#include <string>
#include <vector>

struct ClubSummary {
    size_t totalClients;
    size_t totalTrainers;
    size_t totalSessions;
    size_t completedSessions;
    size_t vipClients;
    double estimatedMonthlyRevenue;
};

class ClubDatabase {
private:
    std::map<int, Client> clients_;
    std::map<int, Trainer> trainers_;
    std::map<int, WorkoutSession> sessions_;
    std::set<std::string> halls_;
    std::vector<IClubObserver*> observers_;
    int nextClientId_;
    int nextTrainerId_;
    int nextSessionId_;
    int nextMembershipId_;

    void notify(const std::string& category, const std::string& details) const;

public:
    ClubDatabase();

    void attachObserver(IClubObserver* observer);
    void loadDemoRecords();

    int addClient(const std::string& fullName, const std::string& phone, int birthYear,
                  const std::string& goal, MembershipTier tier);
    int addTrainer(const std::string& fullName, const std::string& phone, int birthYear,
                   const std::string& specialization, const std::string& qualification,
                   double hourlyRate);
    int createSession(const std::string& title, const std::string& hallName,
                      const std::string& dateTime, int trainerId, int maxCapacity);

    void upgradeClientMembership(int clientId, MembershipTier newTier);
    void bookClientToSession(int clientId, int sessionId);
    void completeWorkoutSession(int sessionId);
    void cancelWorkoutSession(int sessionId);

    Client& getClient(int id);
    const Client& getClient(int id) const;
    Trainer& getTrainer(int id);
    const Trainer& getTrainer(int id) const;
    WorkoutSession& getSession(int id);
    const WorkoutSession& getSession(int id) const;

    const std::map<int, Client>& getClients() const;
    const std::map<int, Trainer>& getTrainers() const;
    const std::map<int, WorkoutSession>& getSessions() const;
    const std::set<std::string>& getHalls() const;

    std::vector<const Client*> getClientsByActivity() const;
    ClubSummary computeSummary() const;
};

#endif
